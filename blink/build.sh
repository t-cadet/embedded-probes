#!/usr/bin/env bash
set -euo pipefail
source .env

# Work from the project directory, wherever the script is called from.
cd "$(dirname "${BASH_SOURCE[0]}")"

: "${STM32G0_HAL:?STM32G0_HAL is not set: run this inside nix-shell}"
LDSCRIPT=stm32g071rb.ld
[ -f "$LDSCRIPT" ] || { echo "missing linker script: $PWD/$LDSCRIPT" >&2; exit 1; }

OUT=build
rm -f build/*
mkdir -p "$OUT"

CPU=(-mcpu=cortex-m0plus -mthumb -mfloat-abi=soft)
CFLAGS=("${CPU[@]}" -std=gnu11 -DSTM32G071xx -DUSE_HAL_DRIVER -DDEBUG
        -O0 -g3 -Wall -ffunction-sections -fdata-sections
        -I. -I"$STM32G0_HAL/include")

# 1. compile
arm-none-eabi-gcc "${CFLAGS[@]}" -c "$SRC".c -o "$OUT/$SRC.o"
arm-none-eabi-gcc "${CFLAGS[@]}" -c syscalls.c -o "$OUT/syscalls.o"

# 2. link
arm-none-eabi-gcc "${CPU[@]}" -T"$LDSCRIPT" \
  --specs=nano.specs --specs=nosys.specs \
  -Wl,--gc-sections -Wl,-Map="$OUT/$SRC.map" \
  "$OUT/$SRC.o" "$OUT/syscalls.o" "$STM32G0_HAL/lib/startup.o" \
  -L"$STM32G0_HAL/lib" -lstm32g0hal -lm \
  -o "$OUT/$SRC.elf"

# 3. image + size
arm-none-eabi-objcopy -O binary "$OUT/$SRC.elf" "$OUT/$SRC.bin"
arm-none-eabi-size "$OUT/$SRC.elf"
