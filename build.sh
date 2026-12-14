#!/bin/sh
set -eu
export LC_ALL=C
mkdir -p build
python3 generate.py
cd build
awk 'NR>2 {print ".globl "$1"\n"$1": ret"}' ../kernel.def | as --64 -o stub.o
objcopy -O pe-x86-64 stub.o stub.obj
ld -mi386pep --no-insert-timestamp --dll -e 0 ../kernel.def stub.obj -o stub.dll --out-implib libkernel.a
g++ -std=c++17 -fno-exceptions -fno-rtti -fno-strict-aliasing -S -masm=intel -mabi=ms -mno-red-zone -fshort-wchar -Os -fpie -fno-jump-tables -fno-asynchronous-unwind-tables -ffreestanding -fno-stack-protector -Wall -Werror ../plugin.cpp -o setup.s
sed -E '/^[[:space:]]*\.(file|ident|type|size|section[[:space:]]+\.note)/d;s/^[[:space:]]*\.section[[:space:]]+\.rodata.*/.text/' setup.s > all.s
cat symbols.s ../hooks.S >> all.s
as --64 all.s -o mod.o
objcopy -O pe-x86-64 mod.o mod.obj
python3 ../version.py
objcopy -I binary -O pe-x86-64 -B i386:x86-64 --rename-section .data=.rsrc,alloc,load,readonly,data,contents version.bin version.obj
ld -mi386pep --no-insert-timestamp --dll --strip-all -e DllMain mod.obj version.obj libkernel.a -o ../HelaBlueberrySet.asi
python3 ../version.py ../HelaBlueberrySet.asi
