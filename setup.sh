#!/bin/bash
echo "=== Eternal Realms Setup ==="

# Check if model exists
if  [ ! -f "models/LFM2-8B-A1B-Q6_K.gguf" ]; then
    echo "ERROR: Model not found in models/ directory."
    echo "Please place LFM2-8B-A1B-Q6_K.gguf in the models/ folder."
    exit 1
fi

# Compile the game
echo "Compiling game..."
make

if [ $? -eq 0 ]; then
    echo "✓ Game compiled successfully!"
    echo ""
    echo "To play: ./eternal_realms"
    echo ""
    echo "Note: Make sure llama-cli is in your PATH"
    echo "If not, run: sudo cp ~/llama.cpp/build/bin/llama-cli /usr/local/bin/"
else
    echo "❌ Compilation failed!"
    exit 1
fi