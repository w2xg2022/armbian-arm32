#
# SPDX-License-Identifier: GPL-2.0
#
# Copyright (c) 2013-2023 Igor Pecovnik, igor@armbian.com
#
# This file is a part of the Armbian Build Framework
# https://github.com/armbian/build/
#
ARCH=armhf
LINUXFAMILY=meson
KERNEL_IMAGE_TYPE='uImage'
KERNEL_INSTALL_TYPE='uinstall'
SRC_LOADADDR='LOADADDR=0x00208000'
NAME_KERNEL=uImage

SERIALCON="ttyAML0"

CPUMIN=504000
CPUMAX=1632000
GOVERNOR=ondemand

SKIP_BOOTSPLASH="yes"

# 6.18 冒烟分支：先看主线 linux-6.18.y 能否编过、meson8b
# machine/clk/pinctrl/mmc/lima/drm/usb 符号是否仍在。板级 DTS 补丁
# 单独放在 archive/meson-6.18，6.12 的其余 backport 暂不迁移，待套补丁结果决定。
declare -g KERNELPATCHDIR="archive/meson-6.18"

case $BRANCH in

	current)
		declare -g KERNEL_MAJOR_MINOR="6.18"
		declare -g KERNELBRANCH="branch:linux-6.18.y" # mainline stable, 冒烟
		;;
esac

family_tweaks_bsp() {
	mkdir -p "$destination/etc/X11/xorg.conf.d"
	cat <<- EOF > "$destination/etc/X11/xorg.conf.d/02-driver.conf"
		Section "OutputClass"
			Identifier "Amlogic"
			MatchDriver "meson"
			Driver "modesetting"
			Option "PrimaryGPU" "true"
		EndSection
	EOF
}
