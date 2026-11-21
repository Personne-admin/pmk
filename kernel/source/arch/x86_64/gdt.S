
    .section .text.gdt_init, "axG", @progbits, gdt_init
    .globl gdt_init
    .type gdt_init, @function
// ret value => rax
gdt_init:
    push %rbx
    push %r12
    subq $0xc, %rsp

    // this core's region => rbx
    call get_gsbase
    mov %rax, %rbx

    // this core's virtual GDT => r12
    leaq "$gdt"(%rip), %r12
    addq %rbx, %r12

    // this core's virtual TSS => rsi
    leaq "$tss"(%rip), %rsi
    addq %rbx, %rsi

    // get the TSS descriptor pointer
    movq %r12, %rdi
    addq $(.Ltss_descriptor - "$gdt"), %rdi

    // base31..base16
    movq %rsi, %rcx
    andq $0xffffff, %rcx
    shlq $16, %rcx

    // base63..base56 excluding flags
    movq %rsi, %rdx
    shrq $24, %rdx
    andq $0xff, %rdx
    shlq $56, %rdx

    // limit | access_byte
    movabsq $0x0000890000000067, %r8

    // build the TSS descriptor entry
    orq  %rdx, %rcx
    orq  %r8, %rcx

    // write the low quad
    movq %rcx, (%rdi)

    // write the high quad
    movq %rsi, %rax
    shrq $32, %rax
    movq %rax, 8(%rdi)

    movq $(.Lgdt_end - "$gdt"), %rcx
    decq %rcx

    movw %cx, (%rsp)
    movq %r12, 2(%rsp)
    lgdt (%rsp)

    addq $0xc, %rsp

    // load gs will clear IA32_GS_BASE,
    // save the pointer to the region
    call get_gsbase
    xchg %rsi, %rax

    // flush the pipeline and reload CS
    leaq 1f(%rip), %rax
    pushq $0x8
    pushq %rax
    lretq
1:
    // load data/extra/stack segemnts
    // to the kernel code segment
    movw $0x10, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %fs
    movw %ax, %gs
    movw %ax, %ss

    // restore the saved IA32_GS_BASE
    call set_gsbase

    // load the task register with the
    // "active" TSS for this core
    movw $0x28, %ax
    ltr %ax

    pop %r12
    pop %rbx
    ret
.size gdt_init, .-gdt_init

    .section .percpu, "aw", @progbits

    .globl "$gdt"
    .type "$gdt", object
"$gdt":
    .quad 0
    .quad 0x00af9b000000ffff // kernel code
    .quad 0x00af93000000ffff // kernel data
    .quad 0x00aff3000000ffff // user data
    .quad 0x00affb000000ffff // user code
.Ltss_descriptor:
    .quad 0
    .quad 0
.Lgdt_end:
.size "$gdt", .-"$gdt"

    .globl "$tss"
    .type "$tss", object
"$tss":
    .long 0
    .quad 0 // rsp0
    .quad 0, 0
    .quad 0
    .quad 0, 0, 0, 0, 0, 0, 0 // ist1..ist7
    .quad 0
    .short 0
    .short 0x68
.size "$tss", .-"$tss"
