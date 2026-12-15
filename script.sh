#!/bin/bash

sudo apt update

sudo apt install qemu-kvm qemu-system-x86

sudo apt-get install git build-essential gdb-multiarch qemu-system-misc qemu-system-riscv gcc-riscv64-linux-gnu binutils-riscv64-linux-gnu

if [ -d "xv6-riscv" ]; then
  rm -rf xv6-riscv
fi

git clone https://github.com/mit-pdos/xv6-riscv.git
cd xv6-riscv
make qemu
