#include <arch/x86_64/limine.hh>

/// TODO: check for not enough RAM
    .section .text.allocate, "axG", @progbits, allocate
    .globl allocate
    .type allocate, @function
// rsi => number of pages requested in bytes
// return => base of allocation
// guarantees not to clobber rdx & r8
allocate:
    // the pointer to the array in rdi, count into rax
    movq limine_memmap_request + LIMINE_MEMMAP_REQUEST_RESPONSE_OFFSET(%rip), %rdi
    movq LIMINE_MEMMAP_RESPONSE_ENTRY_COUNT_OFFSET(%rdi), %rax
    movq LIMINE_MEMMAP_RESPONSE_ENTRIES_OFFSET(%rdi), %rdi

    // page align
    addq $4095, %rsi
    andq $-4096, %rsi

    // r10 => end to start iterator
    leaq -8(%rdi,%rax,8), %r10

    // allocation loop;
    // iterate entries MAX..0 looking for a large
    // enough hole to allocate requested size from
1:
    // the pointer to entry in rdi
    movq (%r10), %rdi

    // verify the entry type is usable
    movq LIMINE_MEMMAP_ENTRY_TYPE_OFFSET(%rdi), %rax
    testq %rax, %rax
    jnz 2f

    // verify the region can sustain the requested
    // allocation size
    movq LIMINE_MEMMAP_ENTRY_LENGTH_OFFSET(%rdi), %rax
    cmpq %rsi, %rax
    jb 2f

    // write back the modified length, carving the
    // allocation into the top of the entry
    subq %rsi, %rax
    movq %rax, LIMINE_MEMMAP_ENTRY_LENGTH_OFFSET(%rdi)

    // (old_limit - requested) + base => pointer to
    // allocated region base
    addq LIMINE_MEMMAP_ENTRY_BASE_OFFSET(%rdi), %rax
    ret

2:
    subq $0x8, %r10
    jmp 1b
.size allocate, .-allocate

    .section .text.phys_to_direct_map, "axG", @progbits, phys_to_direct_map
    .globl phys_to_direct_map
    .type phys_to_direct_map, @function
phys_to_direct_map:
    movq limine_hhdm_request + LIMINE_HHDM_REQUEST_RESPONSE_OFFSET(%rip), %rdi
    addq LIMINE_HHDM_RESPONSE_OFFSET_OFFSET(%rdi), %rax
    ret
.size phys_to_direct_map, .-phys_to_direct_map

    .section .limine_requests.limine_memmap_request, "aG", @progbits, limine_memmap_request
    .globl limine_memmap_request
    .type limine_memmap_request, object
limine_memmap_request:
    .quad LIMINE_MEMMAP_REQUEST_ID
    .quad 0
    .quad 0
.size limine_memmap_request, .-limine_memmap_request

    .section .limine_requests.limine_hhdm_request, "aG", @progbits, limine_hhdm_request
    .globl limine_hhdm_request
    .type limine_hhdm_request, object
limine_hhdm_request:
    .quad LIMINE_HHDM_REQUEST_ID
    .quad 0
    .quad 0
.size limine_hhdm_request, .-limine_hhdm_request
