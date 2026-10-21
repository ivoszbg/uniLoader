.section .text.smc
.global smc

smc:
	smc	#0
	dsb	sy
	isb
	ret
