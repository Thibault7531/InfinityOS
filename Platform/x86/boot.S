.intel_syntax noprefix


# Multiboot header constants
.set ALIGN,     1<<0
.set MEMINFO,   1<<1
.set FLAGS,     ALIGN | MEMINFO
.set MAGIC,     0x1BADB002
.set CHECKSUM,  -(MAGIC + FLAGS)

# Multiboot header
.section .multiboot, "a", @progbits
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM

# Stack (16 KiB)
.section .bss
.align 16
stack_bottom:
.skip 16384
stack_top:

# Kernel entry point
.section .text
.global _start
.type _start, @function
_start:
    # Set up stack pointer
    mov esp, offset stack_top

    # Ensure interrupts are disabled
    cli

    call kernel_init
    call kernel_main

    cli
1:
    hlt
    jmp 1b