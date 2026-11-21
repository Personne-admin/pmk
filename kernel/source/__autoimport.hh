#ifndef __AUTOIMPORT_HH
#define __AUTOIMPORT_HH

#ifndef __ASM__

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = unsigned long;

using i8 = signed char;
using i16 = signed short;
using i32 = signed int;
using i64 = signed long;

using usize = u64;
using isize = i64;

using uptr = usize;
using iptr = isize;

#endif /* __ASM__ */

#endif /* __AUTOIMPORT_HH */
