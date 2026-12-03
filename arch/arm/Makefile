# SPDX-License-Identifier: GPL-2.0
#
# Copyright (c) 2025 Ivaylo Ivanov <ivo.ivanov.ivanov1@gmail.com>

obj-y += arm/start.o arm/load-kernel.o arm/memcpy.o

# The start.o target is built by the parent arch/ dir (this Makefile is
# included by arch/Makefile), so name it explicitly.
$(obj)/arm/start.o: $(srctree)/blob/Image $(srctree)/blob/dtb $(srctree)/blob/ramdisk
