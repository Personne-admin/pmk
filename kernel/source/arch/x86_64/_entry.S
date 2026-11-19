
    .section .text._entry, "ax", @progbits
    .globl _entry
    .type _entry, @function
_entry:
    jmp .

    .size _entry, .-_entry
