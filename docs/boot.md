# Outline of the boot process of the PMK kernel -- Draft v0.1

When Limine transfers control to the elf entry point of pmk,
executions begins in the architecture specific entry point.

For `x86_64` this is `kernel/source/arch/x86_64/_entry.S`
inside the `_entry` function. It begins by invoking the
`smp_init` procedure, which is responsible for allocating
the kernel processor regions--an area in which per-core
options and hardware tables are stored--and copying over
the "template" which is stored in the `.percpu` linker
section.

For these purposes it uses the bootstrap bump allocator
(`kernel/source/arch/x86_64/bump.S`) which carves memory
out directly from the Limine memmap (via `allocate`) and
translates them to direct mappings (`phys_to_direct_map`)
through the Limine provided higher half direct map.

After the allocation, `smp_init` walks the Limine provided
array of `limine_mp_info`, copies out the relevant information
such as the `limine_mp_info::lapic_id` (into a percpu variable
called `$lapic_id`) and assigns all processors a logical core
index (in the percpu variable `$processor_number`) holding index
0 for the bootstrap processor.

Since the bootstrap processor uses the `.percpu` section directly
as it's per-core region, the delta loaded into `IA32_GS_BASE` is
equal to 0.

After being released from the Limine spin loop, the application
processors as well as the bootstrap processor all enter the
`_multiprocessor_entry` symbol, which is responsible from holding
all of them up on a barrier and synchronizing them before continuing
boot.
