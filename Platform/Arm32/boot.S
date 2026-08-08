.global _start
_start:
	ldr sp, =STACK_TOP
	bl kernel_init
	bl kernel_main
    b .
