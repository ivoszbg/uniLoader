/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2022, Ivaylo Ivanov <ivo.ivanov.ivanov1@gmail.com>
 *
 * Samsung S-Boot integration (Exynos 3475 / j2lte):
 *
 *  - Stock-zImage-style head: 8x nop sled, a branch over the zImage magic
 *    at 0x24 and the real entry at 0x40, byte-compatible with what S-Boot
 *    expects from a boot.img kernel.
 *
 *  - S-Boot loads the boot.img kernel at a fixed physical address
 *    (0x20008000 on this platform), which is exactly CONFIG_TEXT_BASE, so
 *    no relocation is needed. This mirrors the generic ARM loader.
 */

#include "asmdefs.h"

.section .text.header
.globl zimg_header
zimg_header:
	mov	r0, r0			@ 8x nop sled, mirrors the stock zImage head
	mov	r0, r0
	mov	r0, r0
	mov	r0, r0
	mov	r0, r0
	mov	r0, r0
	mov	r0, r0
	mov	r0, r0
	b	1f			@ branch over the magic (@0x20 -> 0x40)
	.word	0x016f2818		@ ARM Linux zImage magic @0x24
	.word	0			@ preferred load address (unused)
	.word	_end - zimg_header	@ zImage end address, as stock does
	.space	0x10			@ pad; entry lands on the 64B line @0x40
1:

.section .text.start
.globl _start
.align	2
_start:
	/* Only CPU0 continues; park any secondary cores S-Boot released. */
	mrc	p15, 0, r12, c0, c0, 5	/* MPIDR */
	ands	r12, r12, #0x3
	bne	95f

	.arch_extension	virt

	/* If S-Boot dropped us in Hyp mode, ERET down into SVC. PL1-only
	 * CP15 registers (DACR, TTBCR, ...) UNDEF from Hyp, which would
	 * kill the kernel's first MMU setup instruction. */
	mrs	r1, cpsr
	and	r1, r1, #0x1f
	cmp	r1, #0x1a		/* 0b11010 = Hyp? */
	bne	96f			/* SVC: skip the stub */
	mov	r1, #0
	mcr	p15, 4, r1, c1, c1, 0	/* HCR = 0: stop trapping PL1 */
	mvn	r1, #0
	mcr	p15, 4, r1, c1, c1, 2	/* HCPTR: full coprocessor access */
	mov	r1, #0
	mcr	p15, 4, r1, c2, c0, 2	/* HTTBCR = 0 */
	mov	r1, #0x13		/* SVC | irq+fiq stay masked via SPSR */
	orr	r1, r1, #0xc0
	msr	spsr_cxsf, r1
	adr	r2, 96f			/* SVC continuation */
	msr	elr_hyp, r2
	dsb
	isb
	eret
96:					/* running in SVC now */

	/* ---- sanitize CPU state ---- */
	cpsid	if
	mrc	p15, 0, r12, c1, c0, 0
	bic	r12, #(1 << 12)
	bic	r12, #(1 << 2 | 1 << 1 | 1 << 0)   @ I|C|M + A(alignment check)
	mcr	p15, 0, r12, c1, c0, 0

	ldr	sp, =__stack_bottom

	/* Zero BSS */
	ldr	r0, =__bss_start
	ldr	r1, =__bss_end
	mov	r2, #0
1:	cmp	r0, r1
	strlo	r2, [r0], #4
	blo	1b

	/* main(void* dt, void* kernel, void* ramdisk) */
	ldr	r0, =_dt_start
	ldr	r1, =_kernel_start
	ldr	r2, =_ramdisk_start
	b	main

	b	97f
95:					/* parked secondary */
	wfi
	b	95b
97:

ENTRY(load_kernel_and_jump)
	mov r1, #0      @ machine type = 0 (device tree)
	mov r0, #0      @ reserved
	bx r3
END(load_kernel_and_jump)

/* Embedded payloads - keep them out of the small hot text/rodata image. */
.section .payload, "ax", %progbits
.globl _kernel_start
_kernel_start:
	.incbin "blob/Image"
.globl _kernel_end
_kernel_end:

.align	4
.globl _dt_start
_dt_start:
	.incbin "blob/dtb"
.globl _dt_end
_dt_end:

.align	4
.globl _ramdisk_start
_ramdisk_start:
	.incbin "blob/ramdisk"
.globl _ramdisk_end
_ramdisk_end:

.align	2
.globl kernel_size
kernel_size:
	.word _kernel_end - _kernel_start

.align	2
.globl dtb_size
dtb_size:
	.word _dt_end - _dt_start

.align	2
.globl ramdisk_size
ramdisk_size:
	.word _ramdisk_end - _ramdisk_start
