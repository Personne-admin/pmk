
extern "C" [[noreturn]] void _multiprocessor_entry() {
  asm volatile("outb %%al,%%dx\n" ::"a"('H'), "d"(0xe9));
  for (;;)
    ;
}
