#!/usr/bin/sh

export ARCH=arm64
export CROSS_COMPILE=../gcc-arm-8.3-2019.03-x86_64-aarch64-linux-gnu/bin/aarch64-linux-gnu-
export ANDROID_MAJOR_VERSION=q

KNAME=irminsul
KVER=v0.2.3

echo "  ___           _              _ ";
echo " |_ _|_ _ _ __ (_)_ _  ____  _| |";
echo "  | || '_| '  \\| | ' \\(_-< || | |";
echo " |___|_| |_|_|_|_|_||_/__/\\_,_|_|";
echo " | |/ /___ _ _ _ _  ___| |       ";
echo " | ' </ -_) '_| ' \\/ -_) |       ";
echo " |_|\\_\\___|_| |_||_\\___|_| $KVER";
echo "                                 ";
echo "personal fork of the TreeUI kernel"
echo

PS3='Select variant: '
menuvar=("Permissive" "Enforcing" "Debug" "[Exit]")
select menuvar in "${menuvar[@]}"
do
    case $menuvar in
        "Permissive")
	    KVAR=p
	    export LOCALVERSION=-$KNAME-$KVER$KVAR
	    echo
	    echo "Building $(make -s kernelversion)$LOCALVERSION"
	    echo
	    make exynos7885-a7y18lte_defconfig
	    sed -i 's/# CONFIG_SECURITY_SELINUX_NEVER_ENFORCE is not set/CONFIG_SECURITY_SELINUX_NEVER_ENFORCE=y/g' .config
	    make -j$(nproc --all)
	    break
            ;;
        "Enforcing")
	    KVAR=e
	    export LOCALVERSION=-$KNAME-$KVER$KVAR
	    echo
	    echo "Building $(make -s kernelversion)$LOCALVERSION"
	    echo
	    make exynos7885-a7y18lte_defconfig
	    make -j$(nproc --all)
	    break
            ;;
        "Debug")
	    KVAR=dbg
	    export LOCALVERSION=-$KNAME-$KVER$KVAR
	    echo
	    echo "Building $(make -s kernelversion)$LOCALVERSION"
	    echo
	    make exynos7885-a7y18lte_debug_defconfig
	    make -j$(nproc --all)
	    break
            ;;
        "[Exit]")
            break
            ;;
        *) echo Invalid option.;;
    esac
done
