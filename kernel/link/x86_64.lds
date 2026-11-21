OUTPUT_FORMAT(elf64-x86-64)
ENTRY(_entry)

PHDRS
{
    limine_requests PT_LOAD FLAGS(0x6);
    text PT_LOAD FLAGS(0x5);
    rodata PT_LOAD FLAGS(0x4);
    data PT_LOAD FLAGS(0x6);
}

SECTIONS
{
    . = 0xffffffff80000000;

    .limine_requests : {
        KEEP(*(.limine_requests_start))
        KEEP(*(.limine_requests .limine_requests.*))
        KEEP(*(.limine_requests_end))
    } :limine_requests

    . = ALIGN(CONSTANT(MAXPAGESIZE));

    .text : {
        __kernel_text_start = .;
        *(.text .text.*)
        __kernel_text_end = .;
    } :text

    . = ALIGN(CONSTANT(MAXPAGESIZE));

    .rodata : {
        __kernel_rodata_start = .;
        *(.rodata .rodata.*)
        __kernel_rodata_end = .;
    } :rodata

    . = ALIGN(CONSTANT(MAXPAGESIZE));

    .data : {
        __kernel_data_start = .;
        *(.data .data.*)

        . = ALIGN(64);

        __kernel_percpu_start = .;
        *(.percpu .percpu.*)

        . = ALIGN(64);

        __kernel_percpu_end = .;
        __kernel_data_end = .;
    } :data

    .bss : {
        __kernel_bss_start = .;
        *(.bss .bss.*)
        *(COMMON)
        __kernel_bss_end = .;
    } :data

    /DISCARD/ : {
        *(.eh_frame*)
        *(.note .note.*)
        *(.got .got.*)
    }
}
