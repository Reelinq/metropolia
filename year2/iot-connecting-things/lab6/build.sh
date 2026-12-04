#!/usr/bin/bash
set -e

cd "$(dirname "$(readlink -f "$0")")/firmware"

MODE=release
FLASH=0

for arg in "$@"; do
    case "$arg" in
        debug)   MODE=debug ;;
        release) MODE=release ;;
        flash)   FLASH=1 ;;
        *) echo "Usage: $0 [debug|release] [flash]"; exit 1 ;;
    esac
done

if [[ "$MODE" == "debug" ]]; then
    TYPE=Debug;   DIR=build
else
    TYPE=Release; DIR=build
fi

cmake -G Ninja -B "$DIR" -DCMAKE_BUILD_TYPE="$TYPE"
cmake --build "$DIR" --target iot_device

if [[ "$FLASH" == 1 ]]; then
    sudo openocd -f interface/cmsis-dap.cfg -f target/rp2040.cfg \
        -c "adapter speed 5000" \
        -c "program $DIR/iot_device.elf verify reset exit"
fi
