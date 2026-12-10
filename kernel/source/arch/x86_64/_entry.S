#include <arch/x86_64/limine.hh>

    .section .text._entry, "ax", @progbits
    .globl _entry
    .type _entry, @function
_entry:
    andq $-16, %rsp

    call smp_init
    call gdt_init
    jmp bootstrap_context
.size _entry, .-_entry

    .section .limine_requests_start, "a", @progbits
.quad LIMINE_REQUESTS_START_MARKER
    .section .limine_requests_end, "a", @progbits
.quad LIMINE_REQUESTS_END_MARKER
    .section .limine_requests, "a", @progbits
.quad LIMINE_BASE_REVISION(6)
