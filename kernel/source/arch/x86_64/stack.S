#include <arch/x86_64/stack.hh>
#include <sched/task.hh>

    .section .text.bootstrap_context, "axG", @progbits, bootstrap_context
    .globl bootstrap_context
    .type bootstrap_context, @function
bootstrap_context:
    movq %rsp, %rdx

    leaq thread_trampoline(%rip), %rax
    pushq %rax                              // rip
    pushq $0                                // rbp
    pushq $0                                // rbx
    leaq _multiprocessor_entry(%rip), %rax
    pushq %rax                              // r12: entry
    pushq $0                                // r13: argument
    pushq $0                                // r14
    pushq $0                                // r15

    movq %rdx, %gs:"$bootstrap_task" + SCHED_TASK_CONTEXT_OFFSET + X86_STACK_BASE_OFFSET(%rip)
    movq %rsp, %gs:"$bootstrap_task" + SCHED_TASK_CONTEXT_OFFSET + X86_STACK_ACTIVE_OFFSET(%rip)

    /// derive the init thread identifier from the processor number
    movl %gs:"$processor_number"(%rip), %eax
    movq %rax, %gs:"$bootstrap_task" + SCHED_TASK_IDENTIFIER_OFFSET(%rip)
    movl $SCHED_TASK_RUNNING, %gs:"$bootstrap_task" + SCHED_TASK_STATE_OFFSET(%rip)

    leaq "$bootstrap_task"(%rip), %rax
    addq %gs:"$percpu_delta"(%rip), %rax
    movq %rax, %gs:"$current_task"(%rip)

    xorl %edi, %edi
    movq %rsp, %rsi
    jmp context_switch
.size bootstrap_context, .-bootstrap_context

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
