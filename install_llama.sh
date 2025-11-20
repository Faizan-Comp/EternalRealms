#!/bin/bash
#echo "Installing llama.cpp for Gemma3 AI integration..."

# Clone llama.cpp
#git clone https://github.com/ggerganov/llama.cpp.git
cd llama.cpp

# Build llama.cpp
make

# Create symlink to llama-cli in a directory in PATH
sudo ln -sf $(pwd)/llama-cli /usr/local/bin/llama-cli

echo "Installation complete! Make sure your Gemma3 model is in models/ directory"