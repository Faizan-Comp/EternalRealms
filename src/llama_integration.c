// llama_integration.c
// Updated to avoid whitespace-only responses from LLM and retry once.

#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/stat.h>
#include <sys/types.h>

// ----------------- Helpers -----------------

char* escape_for_json(const char* input) {
    char* output = malloc(strlen(input) * 2 + 1);
    if (!output) return NULL;
    const char* in_ptr = input;
    char* out_ptr = output;
    while (*in_ptr) {
        switch (*in_ptr) {
            case '\"': *out_ptr++ = '\\'; *out_ptr++ = '\"'; break;
            case '\n': *out_ptr++ = '\\'; *out_ptr++ = 'n'; break;
            case '\r': break;
            case '\\': *out_ptr++ = '\\'; *out_ptr++ = '\\'; break;
            default: *out_ptr++ = *in_ptr;
        }
        in_ptr++;
    }
    *out_ptr = '\0';
    return output;
}

/**
 * Parse JSON simple content:
 * - Handles {"content":"..."} legacy
 * - Also tries to find "text":"..." used by some servers
 * Returns a pointer into buffer (which this function may modify).
 * Returns NULL if nothing found.
 */
char* parse_json_content(char* buffer) {
    if (!buffer) return NULL;

    // Try "content":"..."
    char* key = "\"content\":\"";
    char* start = strstr(buffer, key);
    if (!start) {
        // Try "text":"..."
        key = "\"text\":\"";
        start = strstr(buffer, key);
    }
    if (!start) {
        // Try content as an array of objects with "text":
        key = "\"content\":[{\"type\":\"text\",\"text\":\"";
        start = strstr(buffer, key);
        if (start) {
            start += strlen(key);
            char* end = strchr(start, '\"');
            if (!end) return NULL;
            *end = '\0';
            return start;
        }
        // Try error message
        key = "\"error\":";
        start = strstr(buffer, key);
        if (start) {
            // Print raw error
            printf("\n*** AI SERVER ERROR: %s ***\n", buffer);
            return NULL;
        }
        return NULL;
    }

    start += strlen(key);
    char* end = strchr(start, '\"');
    if (!end) return NULL;
    *end = '\0';
    return start;
}

void unescape_json_string(char* str) {
    if (!str) return;
    char* r = str;
    char* w = str;
    while (*r) {
        if (*r == '\\') {
            r++;
            if (!*r) break;
            switch (*r) {
                case 'n': *w++ = '\n'; break;
                case 't': *w++ = '\t'; break;
                case 'r': *w++ = '\r'; break;
                case '\"': *w++ = '\"'; break;
                case '\\': *w++ = '\\'; break;
                default: *w++ = *r; break;
            }
            r++;
        } else {
            *w++ = *r++;
        }
    }
    *w = '\0';
}

static void trim_right_inplace(char* s) {
    if (!s) return;
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len-1])) {
        s[len-1] = '\0';
        len--;
    }
}

static int is_all_whitespace(const char* s) {
    if (!s) return 1;
    while (*s) { if (!isspace((unsigned char)*s)) return 0; s++; }
    return 1;
}

// --------------- External functions prototypes ---------------

int parse_morality_shift(const char* text);
char* get_morality_description(int score);

// --------------- AI client init / free ---------------

int init_ai_model(const char* model_path) {
    printf("Initializing AI System...\n");
    if (system("which curl > /dev/null 2>&1") != 0) {
        printf("ERROR: 'curl' not found. Install curl (sudo apt install curl)\n");
        return 0;
    }
    printf("AI client ready. Make sure llama-server is running on http://127.0.0.1:8080\n");
    return 1;
}

void free_ai_model() {
    printf("AI System resources released.\n");
}

// --------------- Main generate function ---------------

/**
 * Helper: send JSON file at path to server and capture output into out_buf (size out_sz).
 * Returns number of bytes read (0 on failure).
 */
static size_t send_json_and_get_output(const char* json_path, char* out_buf, size_t out_sz) {
    if (!json_path || !out_buf || out_sz == 0) return 0;
    char cmd[1024];
    snprintf(cmd, sizeof(cmd),
        "curl -s -X POST http://127.0.0.1:8080/completion "
        "-H \"Content-Type: application/json\" -d @%s", json_path);

    FILE *fp = popen(cmd, "r");
    if (!fp) return 0;
    size_t len = fread(out_buf, 1, out_sz - 1, fp);
    out_buf[len] = '\0';
    pclose(fp);
    return len;
}

AI_Response generate_ai_response(
    const char* npc_name,
    const char* npc_personality,
    const char* npc_backstory,
    int npc_morality,
    const char* player_input,
    const char* conversation_history,
    int player_morality,
    const char* player_class
) {
    AI_Response response;
    memset(&response, 0, sizeof(response));

    const char *dir_path = "save/conversations";
    struct stat st = {0};
    if (stat(dir_path, &st) == -1) {
        mkdir("save", 0755);
        mkdir(dir_path, 0755);
    }

    // Sanitize name for filename
    char sanitized_name[128];
    snprintf(sanitized_name, sizeof(sanitized_name), "%s", npc_name);
    for (int i = 0; sanitized_name[i]; ++i) if (sanitized_name[i] == ' ') sanitized_name[i] = '_';

    char history_file[256];
    snprintf(history_file, sizeof(history_file), "%s/%s_history.txt", dir_path, sanitized_name);
    FILE *history = fopen(history_file, "a+");
    if (!history) {
        perror("Failed to open conversation history file");
        strcpy(response.response, "I sense a disturbance... I cannot recall our past words.");
        return response;
    }

    // Load existing conversation
    fseek(history, 0, SEEK_END);
    long size = ftell(history);
    fseek(history, 0, SEEK_SET);

    char *full_conversation = NULL;
    if (size > 0) {
        full_conversation = calloc(size + 1, sizeof(char));
        if (full_conversation) fread(full_conversation, 1, size, history);
    }

    const char* conversation_text = full_conversation ? full_conversation : "(This is the beginning of our conversation)";

    // Build prompt
    char* prompt_buffer = malloc(32768);
    if (!prompt_buffer) {
        strcpy(response.response, "My mind is overwhelmed...");
        fclose(history);
        if (full_conversation) free(full_conversation);
        return response;
    }

    snprintf(prompt_buffer, 32768,
        "=== AI-Powered Dialogue ===\n"
        "Role: You are %s, a fantasy RPG character.\n"
        "Personality: %s\n"
        "Backstory: %s\n"
        "Your Morality: %d/100 (%s)\n"
        "Player: A %s with morality %d/100 (%s)\n\n"
        "Example:\nPlayer: \"Who are you?\"\n%s: I am who I am. [MORALITY:0]\n\n"
        "Conversation so far:\n%s\n\n"
        "Player: \"%s\"\n\n"
        "Respond as %s with 1-2 sentences and end with [MORALITY:X].",
        npc_name, npc_personality, npc_backstory,
        npc_morality, get_morality_description(npc_morality),
        player_class, player_morality, get_morality_description(player_morality),
        npc_name, conversation_text, player_input, npc_name
    );

    if (full_conversation) { free(full_conversation); full_conversation = NULL; }

    char* escaped_prompt = escape_for_json(prompt_buffer);
    free(prompt_buffer);
    if (!escaped_prompt) {
        strcpy(response.response, "My thoughts are too tangled...");
        fclose(history);
        return response;
    }

    // Compose JSON -> NOTE: DO NOT include npc_name in stop tokens (it caused immediate stop)
    const char* tmp_json_path = "/tmp/llama_data.json";
    FILE *json_file = fopen(tmp_json_path, "w");
    if (!json_file) {
        perror("Failed to create temp json");
        free(escaped_prompt);
        fclose(history);
        strcpy(response.response, "My mind fades... I cannot think clearly.");
        return response;
    }

    // Default payload (first try)
    fprintf(json_file, "{");
    fprintf(json_file, "\"prompt\":\"%s\", ", escaped_prompt);
    fprintf(json_file, "\"n_predict\":200, ");
    fprintf(json_file, "\"temperature\":0.8, ");
    fprintf(json_file, "\"top_p\":0.95, ");
    // stop tokens that won't immediately match the prompt. DO NOT include "<npc>:" as stop.
    fprintf(json_file, "\"stop\":[\"Player:\",\"\\nPlayer:\",\"=== \"]");
    fprintf(json_file, "}");
    fclose(json_file);
    free(escaped_prompt);

    // Buffer for server output
    char output[8192];
    size_t len = send_json_and_get_output(tmp_json_path, output, sizeof(output));

    // Safety: empty output
    if (len == 0 || strlen(output) < 4) {
        printf("\n*** ERROR: Empty response from AI server (first try). ***\n");
        // Try a safe fallback: retry with milder generation and NO stop tokens
        FILE *json2 = fopen(tmp_json_path, "w");
        if (json2) {
            // lower temperature and remove stops
            fprintf(json2, "{");
            fprintf(json2, "\"prompt\":\"%s\", ", "(fallback) Please respond in 1-2 sentences.");
            fprintf(json2, "\"n_predict\":120, ");
            fprintf(json2, "\"temperature\":0.6, ");
            fprintf(json2, "\"top_p\":0.9");
            fprintf(json2, "}");
            fclose(json2);
            len = send_json_and_get_output(tmp_json_path, output, sizeof(output));
        }
    }

    // Debug print of raw output
    printf("\n--- RAW SERVER OUTPUT ---\n%s\n--------------------------\n", output);

    if (len == 0 || strlen(output) < 4) {
        // Ultimate fallback - do not crash; provide offline fallback message
        strcpy(response.response, "(The NPC is unreachable; the world is silent.)");
        response.morality_shift = 0;
        fprintf(history, "%s: %s\n\n", npc_name, response.response);
        fclose(history);
        return response;
    }

    // Parse content
    char* ai_content = parse_json_content(output);
    if (!ai_content) {
        // If parse failed, try to salvage any text by using the entire raw output (strip JSON)
        // Simple salvage: find first '{' then a following '}' and ignore - we won't do heavy JSON parse here
        // Fail safe: return fallback line
        strcpy(response.response, "(I sense only static and whispers... the connection failed.)");
        response.morality_shift = 0;
        fprintf(history, "%s: %s\n\n", npc_name, response.response);
        fclose(history);
        return response;
    }

    // Unescape and trim
    unescape_json_string(ai_content);
    trim_right_inplace(ai_content);

    // If content is only whitespace, try one retry with altered params (no stops)
    if (is_all_whitespace(ai_content) || strlen(ai_content) == 0) {
        // Retry once: lower temp, smaller n_predict, remove stops
        FILE *json3 = fopen(tmp_json_path, "w");
        if (json3) {
            // Compose prompt that explicitly asks for content-only reply
            char safe_prompt[1024];
            snprintf(safe_prompt, sizeof(safe_prompt),
                "You are %s. Please reply with 1-2 sentences of dialogue only (no leading role names). End with [MORALITY:X].",
                npc_name);
            char* esc = escape_for_json(safe_prompt);
            if (esc) {
                fprintf(json3, "{");
                fprintf(json3, "\"prompt\":\"%s\", ", esc);
                fprintf(json3, "\"n_predict\":120, ");
                fprintf(json3, "\"temperature\":0.6, ");
                fprintf(json3, "\"top_p\":0.9");
                fprintf(json3, "}");
                free(esc);
                fclose(json3);

                len = send_json_and_get_output(tmp_json_path, output, sizeof(output));
                printf("\n--- RAW SERVER OUTPUT (retry) ---\n%s\n--------------------------\n", output);

                if (len > 0) {
                    char* ai_content2 = parse_json_content(output);
                    if (ai_content2) {
                        unescape_json_string(ai_content2);
                        trim_right_inplace(ai_content2);
                        if (!is_all_whitespace(ai_content2) && strlen(ai_content2) > 0) {
                            ai_content = ai_content2;
                        }
                    }
                }
            } else {
                fclose(json3);
            }
        }
    }

    // If still whitespace, final fallback
    if (!ai_content || is_all_whitespace(ai_content) || strlen(ai_content) == 0) {
        strcpy(response.response, "(The stranger remains silent.)");
        response.morality_shift = 0;
        fprintf(history, "%s: %s\n\n", npc_name, response.response);
        fclose(history);
        return response;
    }

    // Extract first meaningful line, remove morality tag
    char copy_buf[4096];
    strncpy(copy_buf, ai_content, sizeof(copy_buf) - 1);
    copy_buf[sizeof(copy_buf)-1] = '\0';

    char* morality_marker = strstr(copy_buf, "[MORALITY:");
    if (morality_marker) *morality_marker = '\0';

    // pick first non-empty non-stage-direction line
    char* final_line = NULL;
    char* tok = strtok(copy_buf, "\n\r");
    while (tok) {
        // trim leading whitespace
        while (*tok && isspace((unsigned char)*tok)) tok++;
        if (*tok && *tok != '>' && *tok != '*' && *tok != '(') { final_line = tok; break; }
        tok = strtok(NULL, "\n\r");
    }

    if (!final_line) {
        strcpy(response.response, "(The stranger remains silent.)");
    } else {
        // strip any leading "NPC: " prefixes
        char prefix[256];
        snprintf(prefix, sizeof(prefix), "%s: ", npc_name);
        size_t prelen = strlen(prefix);
        while (strncmp(final_line, prefix, prelen) == 0) final_line += prelen;
        // copy into response
        strncpy(response.response, final_line, sizeof(response.response) - 1);
        response.response[sizeof(response.response)-1] = '\0';
    }

    // parse morality shift from the raw ai content (original output buffer may still contain it)
    response.morality_shift = parse_morality_shift(output); // safe: returns 0 if not found

    // final whitespace check and save
    if (is_all_whitespace(response.response) || strlen(response.response) == 0) {
        strcpy(response.response, "(The stranger remains silent.)");
    }

    fprintf(history, "%s: %s\n\n", npc_name, response.response);
    fclose(history);
    return response;
}

// parse morality tag [MORALITY:X]
int parse_morality_shift(const char *text) {
    if (!text) return 0;
    const char *tag = strstr(text, "[MORALITY:");
    if (!tag) return 0;
    int shift = 0;
    sscanf(tag, "[MORALITY:%d", &shift);
    return shift;
}

//  llama.cpp/build/bin/llama-server -m models/LFM2-8B-A1B-Q6_K.gguf -c 2048 --log-disable