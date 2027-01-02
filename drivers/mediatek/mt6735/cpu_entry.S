.section .text.cpu_entry
.global cpu_entry
.global cpu_spin_table
.global cpu_entry_end

cpu_entry:
	mrs	x1, mpidr_el1
	tst	x1, #1
	b	1f
	ldr	x1, =0x10211010
	mov	w2, #2048
	str	w2, [x1]
	str	w2, [x1, #256]
1:
	str	xzr, [x0]
1:
	wfe
	ldr	x30, [x0]
	cbnz	x30, 1f
	b	1b
1:
	mov	x0, #0
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	ret

.p2align 3
cpu_spin_table:
	.8byte	1
	.8byte	1
	.8byte	1

cpu_entry_end:

.text
