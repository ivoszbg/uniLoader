/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2026, Samsung Galaxy J2 (2016, SM-J200G, j2lte) support
 * for uniLoader. Exynos 3475, 540x960 AMOLED.
 *
 * S-Boot leaves the DECON display engine scanning out a boot logo
 * framebuffer at 0x57E05000, so we reuse it as a simplefb console after
 * enabling the hardware trigger in the SoC init.
 */

#include <board.h>
#include <util.h>
#include <main/main.h>
#include <stdint.h>
#include <string.h>
#include <drivers/framework.h>
#include <lib/simplefb.h>
#include <lib/debug.h>
#include <soc/exynos3475.h>

/* Boot logo framebuffer left behind by S-Boot (ARGB8888, 540x960). */
#define FB_ADDRESS	0x57e05000
#define FB_WIDTH	540
#define FB_HEIGHT	960

int j2lte_init(void)
{
	soc_init();

	return 0;
}

static struct video_info j2lte_fb = {
	.format = FB_FORMAT_ARGB8888,
	.width = FB_WIDTH,
	.height = FB_HEIGHT,
	.stride = 4,
	.address = (void *)FB_ADDRESS,
};

static const struct device j2lte_devices[] = {
	{ "simplefb", &j2lte_fb, "fb" },
};

struct board_data board_ops = {
	.name = "samsung-j2lte",
	.ops = {
		.early_init = j2lte_init,
	},
	.devices = j2lte_devices,
	.num_devices = ARRAY_SIZE(j2lte_devices),
	.quirks = 0
};
