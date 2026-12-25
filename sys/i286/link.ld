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
        . = ALIGN(8);
        _devlist_mainbus_begin = .;
        KEEP(*(.devlist.mainbus))
        _devlist_mainbus_end = .;
        _devlist_isa_begin = .;
        KEEP(*(.devlist.isa))
        _devlist_isa_end = .;
        _buslist_begin = .;
        KEEP(*(.buslist))
        _buslist_end = .;
        . = ALIGN(4);
        _data_len = .;
    }

    .bss (NOLOAD) :
    {
        *(.bss .bss.*)
        *(COMMON)
    }
    
    _data_size = .;
}