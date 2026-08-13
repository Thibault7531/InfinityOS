.intel_syntax noprefix

.section .text
.global _setGDT
.type _setGDT, @function
_setGDT:
    lgdt [rdi]
    ret

.global _reloadSegments
.type _reloadSegments, @function
_reloadSegments:
    push 0x08
    lea rax, [rip + .reloadCS]
    push rax
    retfq

.reloadCS:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    ret