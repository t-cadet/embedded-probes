#!/usr/bin/env bash
set -euo pipefail
source .env

./run.sh
echo ""

openocd -f interface/stlink-dap.cfg -c "transport select dapdirect_swd" -f target/stm32g0x.cfg &
OPENOCD_PID=$!

cleanup() {
    kill "$OPENOCD_PID" 2>/dev/null || true
    wait "$OPENOCD_PID" 2>/dev/null || true
}
trap cleanup EXIT INT TERM

# Wait until OpenOCD's GDB server is ready
until (echo > /dev/tcp/localhost/3333) 2>/dev/null; do
    kill -0 "$OPENOCD_PID" 2>/dev/null || {
        echo "OpenOCD exited unexpectedly"
        exit 1
    }
    sleep 0.05
done

arm-none-eabi-gdb "build/$SRC.elf" \
    -ex "target extended-remote localhost:3333" \
    -ex "monitor reset halt" \
    -ex "load" \
    -ex "break main" \
    -ex "continue" \
    -ex "set confirm off" \
    -ex "tui enable"
