#pragma once

// The Vista SDK declares the VC8 x86 bit-test intrinsics with volatile
// operands. Preserve their intrinsic names and match winnt.h in either include
// order.
#if !defined(__INTRIN_H_) && defined(_M_IX86) && _MSC_VER == 1400
#pragma push_macro("_interlockedbittestandset")
#pragma push_macro("_interlockedbittestandreset")
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#define _interlockedbittestandset(base, bit)                                   \
  _interlockedbittestandset(volatile base, bit)
#define _interlockedbittestandreset(base, bit)                                 \
  _interlockedbittestandreset(volatile base, bit)
#include <intrin.h>
#pragma pop_macro("_interlockedbittestandreset")
#pragma pop_macro("_interlockedbittestandset")
#else
#include <intrin.h>
#endif
