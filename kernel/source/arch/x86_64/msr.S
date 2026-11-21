#include <arch/x86_64/msr.hh>

    .section .text.set_gsbase, "axG", @progbits, set_gsbase
    .globl set_gsbase
    .type set_gsbase, @function
// value => rsi
set_gsbase:
    movl $IA32_GS_BASE, %ecx

    movl %esi, %eax
    movq %rsi, %rdx
    shrq $32, %rdx
    wrmsr

    ret
.size set_gsbase, .-set_gsbase

    .section .text.get_gsbase, "axG", @progbits, get_gsbase
    .globl get_gsbase
    .type get_gsbase, @function
// ret value => rax
get_gsbase:
    movl $IA32_GS_BASE, %ecx

    rdmsr
    shlq $32, %rdx
    orq %rdx, %rax

    ret
.size get_gsbase, .-get_gsbase
