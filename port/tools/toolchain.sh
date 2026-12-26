#!/bin/sh
# Builds sh-elf binutils and GCC into /opt/q3/sh-elf. Run it in the q3-gccport container; the archives are in
# build/port/archives. The configure options follow the Sonic Adventure project (MIT, Copyright (c) 2026 Kyle Mayer).
set -e
jobs=${JOBS:-6}
here=$(cd "$(dirname "$0")" && pwd)
archives=$(cd "$here/../../build/port/archives" && pwd)
top=/opt/q3
prefix=$top/sh-elf
work=$top/work

[ ! -x "$prefix/bin/sh-elf-gcc" ] || { echo "$prefix is already built"; exit 0; }
(cd "$archives" && sha256sum -c "$here/toolchain.sha256")
mkdir -p "$work"
for p in binutils gcc gcc/gmp gcc/mpfr gcc/mpc; do
    [ ! -e "$work/$p/.unpacked" ] || continue
    mkdir -p "$work/$p"
    tar -xf "$archives/${p#gcc/}"-*.tar.* -C "$work/$p" --strip-components=1
    touch "$work/$p/.unpacked"
done
export PATH="$prefix/bin:$PATH"

mkdir -p "$work/binutils.build" "$work/gcc.build"
cd "$work/binutils.build"
[ -f Makefile ] || ../binutils/configure --prefix="$prefix" --target=sh-elf --disable-nls --disable-werror \
    --without-zstd --enable-deterministic-archives
make -j"$jobs" MAKEINFO=true
make install MAKEINFO=true

cd "$work/gcc.build"
[ -f Makefile ] || ../gcc/configure --prefix="$prefix" --target=sh-elf --enable-languages=c --with-newlib \
    --without-headers --with-endian=little --with-cpu=m4-single-only --disable-multilib --disable-nls \
    --disable-shared --disable-threads --disable-lto --without-isl --without-zstd --disable-libssp \
    --disable-libquadmath --disable-libgomp
make -j"$jobs" all-gcc configure-target-libgcc MAKEINFO=true
# libgcc needs libgcc_tm.h first; its makefile does not say so for one object.
make -C sh-elf/libgcc libgcc_tm.h
make -j"$jobs" all-target-libgcc MAKEINFO=true
make install-gcc install-target-libgcc MAKEINFO=true
echo "toolchain built"
