ENTRY(_start)

SECTIONS
{
    . = 1M;

    .header : AT(ADDR(.header))
    {
        _header_start = .;
        KEEP(*(.multiboot))
        _header_end = .;
    }

    ASSERT(_header_end - 1M <= 8192, "Error: Multiboot header too far from start!")

    .text : ALIGN(4K)
    {
        KEEP(*(.multiboot))
        *(.text)
        *(.text.*)
    }

    .rodata : ALIGN(4K)
    {
        *(.rodata)
        *(.rodata.*)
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

    /DISCARD/ :
    {
        *(.note.gnu.build-id)
        *(.note.*)
        *(.comment)
    }
}