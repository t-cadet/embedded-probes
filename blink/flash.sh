#!/usr/bin/env bash
set -euo pipefail
source .env

openocd \
  -f interface/stlink.cfg \
  -f target/stm32g0x.cfg \
  -c "program build/$SRC.elf verify reset exit"
