.intel_syntax noprefix

# Kernel entry point
.section .text
.global _start
.type _start, @function
_start:
    call kernel_init
    call kernel_main

    cli
1:
    hlt
    jmp 1b