cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$HOME/Lib/FireworkCloud"
cmake --build build
cmake --install build
