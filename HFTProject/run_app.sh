# Run the command below on new projects
# `cmake --preset HFT -DCMAKE_EXPORT_COMPILE_COMMANDS=ON`

# We need this so that clangd can traverse the project
GIT_ROOT="$(git rev-parse --show-toplevel)"
ln -s "$GIT_ROOT/HFTProject/build/compile_commands.json" "$GIT_ROOT/"
cmake --build build
./build/src/HFT
