#!/bin/bash

../AIK-Linux-v3.8-ALL2/AIK-Linux/unpackimg.sh

rm ../AIK-Linux-v3.8-ALL2/AIK-Linux/split_img/a7y18lte.img-dt
rm ../AIK-Linux-v3.8-ALL2/AIK-Linux/split_img/a7y18lte.img-kernel
cp arch/arm64/boot/dtb.img ../AIK-Linux-v3.8-ALL2/AIK-Linux/split_img/a7y18lte.img-dt
cp arch/arm64/boot/Image ../AIK-Linux-v3.8-ALL2/AIK-Linux/split_img/a7y18lte.img-kernel

# --original: repack with the untouched ramdisk from split_img.
# Without it repackimg.sh re-packs ramdisk/ via `sudo find | cpio`, which
# fails in non-interactive shells (root-owned dir + no tty) and silently
# produces an empty ~20-byte ramdisk -> kernel panics with
# "VFS: Unable to mount root fs on unknown-block(0,0)".
../AIK-Linux-v3.8-ALL2/AIK-Linux/repackimg.sh --original --original

mv ../AIK-Linux-v3.8-ALL2/AIK-Linux/image-new.img ../AIK-Linux-v3.8-ALL2/AIK-Linux/imgs/Irminsul_$(date +%m%d%Y_%H%M%S).img

