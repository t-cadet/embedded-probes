{ pkgs ? import <nixpkgs> {} }:
pkgs.mkShell {
  packages = with pkgs; [
    gcc-arm-embedded
    gcc
    gnumake
    glibc.static
    pkgs.openocd
    stm32g0-hal
  ];
  STM32G0_HAL = "${pkgs.stm32g0-hal}";
}

