// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2022, Ivaylo Ivanov <ivo.ivanov.ivanov1@gmail.com>
 * Copyright (c) 2026, Igor Belwon <igor.belwon@mentallysanemainliners.org>
 */

#include <main/boot.h>
#include <string.h>

void arch_load_kernel(void* kernel, void* dt, void* ramdisk, void* kernel_dist,
		      void* ramdisk_dist)
{
	memcpy(kernel_dist, kernel, (unsigned long) &kernel_size);
#ifndef CONFIG_RAMDISK_NO_COPY
	__optimized_memcpy(ramdisk_dist, ramdisk, (unsigned long) &ramdisk_size);
#endif
	load_kernel_and_jump(dt, 0, 0, 0, kernel_dist);
}
