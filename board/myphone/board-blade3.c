/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2027, SuperPou1 <superpou1filip@gmail.com>
 */

#include <board.h>
#include <util.h>
#include <drivers/framework.h>
#include <lib/simplefb.h>

static struct video_info blade3_fb = {
	.format = FB_FORMAT_ARGB8888,
	.width = 736,
	.height = 1520,
	.stride = 4,
	.scale = 1,
	.address = (void *)0x7eff0000
};

static const struct device blade3_devices[] = {
	{ "simplefb", &blade3_fb, "fb" },
};

struct board_data board_ops = {
	.name = "myphone-blade3",
	.devices = blade3_devices,
	.num_devices = ARRAY_SIZE(blade3_devices),
	.quirks = 0
};
