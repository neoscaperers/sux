ENTRY(_i286_entry)
OUTPUT_FORMAT(elks)

SECTIONS {
    /DISCARD/ : { *(.comment) }

    . = 0;

    .text 0x0000 :
    {
        *(.text .text.*)
    }
    
    _text_size = .;

    . = 0;
    .data 0x0000 :
    {
        *(.bootpage)
        *(.data .data.*)
        *(.rodata .rodata.*)
    }

    .bss (NOLOAD) :
    {
        *(.bss .bss.*)
        *(COMMON)
    }
    
    _data_size = .;
}