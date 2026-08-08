ENTRY(_start)

SECTIONS
{
    . = 0x40000000;

    .startup . : { boot.o(.text) }

    .text : ALIGN(4K)
    {
        KEEP(*(.multiboot))
        *(.text)
        *(.text.*)
    }

    .init_array : ALIGN(4)
    {
        __init_array_start = .;
        KEEP(*(.init_array .init_array.*))
        KEEP(*(.ctors .ctors.*))
        __init_array_end = .;
    }

    .data : ALIGN(4K)
    {
        *(.data)
        *(.data.*)
    }

    .bss : ALIGN(4K)
    {
        *(COMMON)
        *(.bss)
        *(.bss.*)
    }

    . = ALIGN(8);
    . += 0x1000;
    STACK_TOP = .;

    /DISCARD/ :
    {
        *(.note.gnu.build-id)
        *(.note.*)
        *(.comment)
    }
}