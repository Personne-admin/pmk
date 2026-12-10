
    .section .text.context_switch, "axG", @progbits, context_switch
    .globl context_switch
    .type context_switch, @function
// rdi => outgoing saved-RSP slot
// rsi => incoming saved RSP
context_switch:
    testq %rdi, %rdi
    jz 1f

    pushq %rbp
    pushq %rbx
    pushq %r12
    pushq %r13
    pushq %r14
    pushq %r15
    movq %rsp, (%rdi)
1:
    movq %rsi, %rsp
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rbx
    popq %rbp
    ret
.size context_switch, .-context_switch

    .section .text.thread_trampoline, "axG", @progbits, thread_trampoline
    .globl thread_trampoline
    .type thread_trampoline, @function
thread_trampoline:
    /// TODO; release scheduler locks
    movq %r13, %rdi
    callq *%r12
    /// TODO; call thread_exit
    ud2
.size thread_trampoline, .-thread_trampoline
