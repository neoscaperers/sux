ENTRY(_i286_entry)
OUTPUT_FORMAT(elks)

SECTIONS {
    /DISCARD/ : { *(.comment) }

    . = 0;

    _text_start = .;
    .text 0x0000 :
    {
        *(.text .text.*)
    }
    _text_end = .;

    _text_size = _text_end - _text_start;

    . = 0;
    _data_start = .;
    .data 0x0000 :
    {
        *(.data .data.*)
        *(.rodata .rodata.*)
    }

    .bss (NOLOAD) :
    {
        *(.bss .bss.*)
        *(COMMON)
    }
    _data_end = .;

    _data_size = _data_end - _data_start;
}