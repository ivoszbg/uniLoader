// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2025, Alexandru Chimac <alex@chimac.ro>
 * Copyright (c) 2024, Ivaylo Ivanov <ivo.ivanov.ivanov1@gmail.com>
 * Copyright (c) 2026, Matthieu Gomes <matthieu.gomes@ensea.fr>
 */

#include <board.h>
#include <util.h>
#include <drivers/framework.h>
#include <lib/simplefb.h>

static struct video_info a50_fb = {
	.format = FB_FORMAT_ARGB8888,
	.width = 1080,
	.height = 2340,
	.stride = 4,
	.address = (void *)0xca000000
};

static const struct device a50_devices[] = {
	{ "simplefb", &a50_fb, "fb" },
};

struct board_data board_ops = {
	.name = "samsung-a50",
	.devices = a50_devices,
	.num_devices = ARRAY_SIZE(a50_devices),
	.quirks = 0
};
