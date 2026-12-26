#!/bin/bash

../AIK-Linux-v3.8-ALL2/AIK-Linux/unpackimg.sh

rm ../AIK-Linux-v3.8-ALL2/AIK-Linux/split_img/a7y18lte.img-dt
rm ../AIK-Linux-v3.8-ALL2/AIK-Linux/split_img/a7y18lte.img-kernel
cp arch/arm64/boot/dtb.img ../AIK-Linux-v3.8-ALL2/AIK-Linux/split_img/a7y18lte.img-dt
cp arch/arm64/boot/Image ../AIK-Linux-v3.8-ALL2/AIK-Linux/split_img/a7y18lte.img-kernel

../AIK-Linux-v3.8-ALL2/AIK-Linux/repackimg.sh --original

mv ../AIK-Linux-v3.8-ALL2/AIK-Linux/image-new.img ../AIK-Linux-v3.8-ALL2/AIK-Linux/imgs/Irminsul-0.2.2_$(date +%m%d%Y_%H%M%S).img

