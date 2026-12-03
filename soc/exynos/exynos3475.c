/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2026, Exynos 3475 support for uniLoader
 */

#include <soc/exynos3475.h>
#include <string.h>

void soc_init(void)
{
	/*
	 * S-Boot hands us a live DECON scanout of its boot logo but with
	 * the trigger control left unset, so nothing written to the
	 * framebuffer is ever fetched. Enable the hardware trigger exactly
	 * like the vendor and mainline 3475 display drivers do.
	 */
	writel(EXYNOS3475_DECON_TRIG_HW,
	       (void *)(EXYNOS3475_DECON_F_BASE + EXYNOS3475_DECON_TRIG_CON));
}
