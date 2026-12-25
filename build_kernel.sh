#!/usr/bin/sh

export ARCH=arm64
export CROSS_COMPILE=../gcc-linaro-4.9.4-2017.01-x86_64_aarch64-linux-gnu/bin/aarch64-linux-gnu-
export ANDROID_MAJOR_VERSION=q

KNAME=irminsul
KVER=v0.2.1
KVAR=e
export LOCALVERSION=-$KNAME-$KVER$KVAR

echo "  ___           _              _ ";
echo " |_ _|_ _ _ __ (_)_ _  ____  _| |";
echo "  | || '_| '  \\| | ' \\(_-< || | |";
echo " |___|_| |_|_|_|_|_||_/__/\\_,_|_|";
echo " | |/ /___ _ _ _ _  ___| |       ";
echo " | ' </ -_) '_| ' \\/ -_) |       ";
echo " |_|\\_\\___|_| |_||_\\___|_|       ";
echo "                                 ";
echo "personal fork of the TreeUI kernel"

echo
echo "Building $(make -s kernelversion)$LOCALVERSION"
echo

make exynos7885-a7y18lte_defconfig
make -j$(nproc --all)
