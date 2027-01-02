// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2022, Ivaylo Ivanov <ivo.ivanov.ivanov1@gmail.com>
 * Copyright (c) 2026, Igor Belwon <igor.belwon@mentallysanemainliners.org>
 */

#include <board.h>
#include <lib/debug.h>
#include <main/boot.h>
#include <main/boot-fdt.h>
#include <string.h>

extern struct board_data board_ops;

void boot_kernel(void* dt, void* kernel, void* ramdisk)
{
	void *kernel_dist, *ramdisk_dist;

#ifdef CONFIG_LIBFDT
	patch_dtb(&dt);
#endif

	if (board_ops.memory) {
		/* If the kernel is present, the unpacked kernel might corrupt it */
		ramdisk_dist = board_ops.memory->start;
		/* FIXME:
		 * - struct memory MUST NOT include uniLoader itself
		 * - Alignment
		 * - etc...
		 */
		kernel_dist = board_ops.memory->start + ramdisk_size;
	} else {
		ramdisk_dist = (void*)CONFIG_RAMDISK_ENTRY;
		kernel_dist = (void*)CONFIG_PAYLOAD_ENTRY;
	}

	printk(KERN_INFO, "Booting kernel...\n");
	arch_load_kernel(kernel, dt, ramdisk, kernel_dist, ramdisk_dist);
}
