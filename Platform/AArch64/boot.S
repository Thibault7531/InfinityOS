.global _start
_start:
	bl kernel_init
	bl kernel_main
    b .
