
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
