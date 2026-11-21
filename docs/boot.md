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
equal to 0, while the application processors have the real delta
between the `.percpu` section and their allocated regions loaded
into `IA32_GS_BASE` allow for accessing the data stored there via
`gs` relative addressing modes.

After this model specific register configuration, the bootstrap
processor and all of the application processors enter `gdt_init`,
which for the sake of not having to synchronize between each other
does not use one global descriptor table and perform "descriptor
cache juggling", instead has each core allocate a pseudo-register
on their stack, create the task state segment segment descriptor
in the global descriptor table--holding the virtual address of the
task state segment in the base fields including the extended quad--
then fill in the pseduo-register and load it into the global
descriptor table register.

After the new global descriptor table is loaded, `gdt_init` then
performs a long return in order to flush the pipeline and reload
the code segment selector register with the new kernel code value.

Further it reloads the other segment selector registers to the
kernel data descriptor. As this loads the `gs` additional segment
selector register, it invalidates / zeros `IA32_GS_BASE`. For this
reason, before the load the old value is saved into `rsi` and restored
afterwards.

Lastly all application processors as well as the bootstrap processor
enter the `_multiprocessor_entry` symbol, which is responsible from
holding all of them up on a barrier and synchronizing them before
continuing boot.
