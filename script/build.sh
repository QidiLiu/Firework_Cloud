set -euo pipefail

cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX="$HOME/Lib/FireworkCloud" \
    -DCMAKE_PREFIX_PATH="$HOME/Lib/CoACD;$HOME/Lib/FireworkCloud"
cmake --build build
cmake --install build
