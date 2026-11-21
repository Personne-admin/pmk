#include <arch/x86_64/limine.hh>
#include <arch/x86_64/msr.hh>

    .section .text.smp_init, "axG", @progbits, smp_init
    .globl smp_init
    .type smp_init, @function
smp_init:
    // load the limine mp response pointer and core count
    movq limine_smp_request + LIMINE_MP_REQUEST_RESPONSE_OFFSET(%rip), %rdi
    movl LIMINE_MP_RESPONSE_BSP_LAPIC_ID_OFFSET(%rdi), %eax
    movl %eax, "$lapic_id"(%rip)

    movq LIMINE_MP_RESPONSE_CPU_COUNT_OFFSET(%rdi), %r8

    // percpu_end - percpu_start * cpucount-1
    //      => allocation size in rsi
    decq %r8
    jz 5f

    leaq __kernel_percpu_end(%rip), %rdx
    leaq __kernel_percpu_start(%rip), %rax
    subq %rax, %rdx
    movq  %r8, %rsi
    imulq %rdx, %rsi

    // region size in rdx in qwords
    shrq $3, %rdx

    call allocate
    call phys_to_direct_map
    movq %rax, dyn_percpu_base(%rip)
    xor %r10, %r10
1:
    movq %rdx, %rcx
    movq %rax, %rdi
    leaq __kernel_percpu_start(%rip), %rsi

    // copy the template to this region
    repz movsq

    // cpu number assigning
    incq %r10
    // calculate a pointer to the current
    // region's $processor_number symbol
    leaq "$processor_number"(%rip), %rsi
    leaq __kernel_percpu_start(%rip), %rcx
    subq %rcx, %rsi
    addq %rax, %rsi

    // store the cpu count
    movl %r10d, (%rsi)

    // r8 is the AP region iterator
    decq %r8
    jz 2f

    // end of current core's region is followed
    // by the start of the next core's region
    movq %rdi, %rax
    jmp 1b

2:
    // TODO bootup APs
    movq limine_smp_request + LIMINE_MP_REQUEST_RESPONSE_OFFSET(%rip), %rdi
    movq LIMINE_MP_RESPONSE_CPU_COUNT_OFFSET(%rdi), %rcx
    movq LIMINE_MP_RESPONSE_CPUS_OFFSET(%rdi), %rdi

    // region iterator => r10
    // region size in bytes => rdx
    movq dyn_percpu_base(%rip), %r10
    shlq $3, %rdx

    // bootup loop;
    // iterate entries 1..MAX sending
    // them to the cpu bootup stub
3:
    movq (%rdi), %rsi

    // skip the bootstrap processor
    movl LIMINE_MP_INFO_LAPIC_ID_OFFSET(%rsi), %eax
    cmpl %eax, "$lapic_id"(%rip)
    je 4f

    // assign the current region to
    // this application processor
    movq %r10, LIMINE_MP_INFO_EXTRA_ARGUMENT_OFFSET(%rsi)

    // calculate a pointer to this
    // region's $lapic_id
    leaq "$lapic_id"(%rip), %r8
    leaq __kernel_percpu_start(%rip), %rax
    subq %rax, %r8
    addq %r10, %r8

    // copy limine's lapic_id
    movl LIMINE_MP_INFO_LAPIC_ID_OFFSET(%rsi), %eax
    movl %eax, (%r8)

    // give the AP a gentle
    // but firm kick :>
    leaq ap_landing_pad(%rip), %rax
    xchgq %rax, LIMINE_MP_INFO_GOTO_ADDRESS_OFFSET(%rsi)

    // next region to allocate
    addq %rdx, %r10
4:
    // next pointer in array of pointers
    addq $8, %rdi

    decq %rcx
    jz 5f

    jmp 3b

5:
    // GSBASE holds the *delta* between
    // .percpu and the real region; for
    // the BSP, there the delta is 0
    xor %rsi, %rsi
    call set_gsbase
    ret
.size smp_init, .-smp_init

    .section .text.ap_landing_pad, "axG", @progbits, ap_landing_pad
    .globl ap_landing_pad
    .type ap_landing_pad, @function
ap_landing_pad:
    // calculate the delta from the
    // percpu section to the region
    movq LIMINE_MP_INFO_EXTRA_ARGUMENT_OFFSET(%rdi), %rsi

    leaq __kernel_percpu_start(%rip), %rax
    subq %rax, %rsi

    call set_gsbase

    call _multiprocessor_entry
    ud2
.size ap_landing_pad, .-ap_landing_pad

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

    .section .limine_requests.limine_smp_request, "aG", @progbits, limine_smp_request
    .globl limine_smp_request
    .type limine_smp_request, object
limine_smp_request:
    .quad LIMINE_MP_REQUEST_ID
    .quad 0
    .quad 0
    .quad LIMINE_MP_REQUEST_X86_64_X2APIC
.size limine_smp_request, .-limine_smp_request

    .section .data.dyn_percpu_base, "awG", @progbits, dyn_percpu_base
    .globl dyn_percpu_base
    .type dyn_percpu_base, object
dyn_percpu_base:
    .quad 0
.size dyn_percpu_base, .-dyn_percpu_base

    .section .percpu, "aw", @progbits

    .globl "$processor_number"
    .type "$processor_number", object
"$processor_number":
    .long 0
.size "$processor_number", .-"$processor_number"

    .globl "$lapic_id"
    .type "$lapic_id", object
"$lapic_id":
    .long 0
.size "$lapic_id", .-"$lapic_id"
