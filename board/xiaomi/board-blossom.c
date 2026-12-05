// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2026 Ryo "evilMyQueen" Yamada <evilMyQueen@mainlining.org>
 *
 * This is a generic uniLoader port for Xiaomi Blossom devices:
 * Poco C3, C31
 * Redmi 9A, 9I, 9AT, 10A, 9A Sport, 9I Sport, 9 Active, 9 India,
 * 9C and 9C NFC
 *
 * Works with R vendor only.
 */

#include <board.h>
#include <util.h>
#include <string.h>
#include <drivers/framework.h>
#include <lib/simplefb.h>
#include <lib/debug.h>

#define UART_BASE 0x11002000
#define UART_LSR_BASE	0x14
#define UART_LSR_DR 	0x01 	/* Data ready */
#define UART_LSR_THRE 	0x20 	/* TX holding register empty */

#ifdef CONFIG_EARLYCON
void uart_putc(char ch)
{
	while (!(readl((void *)(UART_BASE + UART_LSR_BASE)) & UART_LSR_THRE))
		;

	writel(ch, (void *)UART_BASE);
}

void uart_puts(const char *s)
{
	while (*s != '\0') {
		uart_putc(*s);
		s++;
	}
}
#endif

static struct video_info blossom_fb = {
	.format = FB_FORMAT_ARGB8888,
	.width = 736,
	.height = 1600,
	.stride = 4,
	.scale = 1,
	.address = (void *)0x7ec50000
};

static const struct device blossom_devices[] = {
	{ "simplefb", &blossom_fb, "fb" },
};

struct board_data board_ops = {
	.name = "xiaomi-blossom",
	.devices = blossom_devices,
	.num_devices = ARRAY_SIZE(blossom_devices),
	.quirks = 0
};
