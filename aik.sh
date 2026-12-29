#!/usr/bin/bash

rm ../AIK-Linux-v3.8-ALL2/AIK-Linux/split_img/a7y18lte.img-dt ../AIK-Linux-v3.8-ALL2/AIK-Linux/split_img/a7y18lte.img-kernel
cp arch/arm64/boot/dtb.img ../AIK-Linux-v3.8-ALL2/AIK-Linux/split_img/a7y18lte.img-dt
cp arch/arm64/boot/Image ../AIK-Linux-v3.8-ALL2/AIK-Linux/split_img/a7y18lte.img-kernel

../AIK-Linux-v3.8-ALL2/AIK-Linux/repackimg.sh --original

mv --verbose ../AIK-Linux-v3.8-ALL2/AIK-Linux/image-new.img ../AIK-Linux-v3.8-ALL2/AIK-Linux/imgs/$(strings arch/arm64/boot/Image | grep irminsul | tail -n 1)_$(date +%m%d%Y_%H%M%S).img

