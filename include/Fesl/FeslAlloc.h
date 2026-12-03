#pragma once
// FESL::Alloc / FESL::Free: the FESL library's allocation front ends, over the
// allocator object whose pointer is at 0x00C1D9E0 (Fesl::Allocator slots 7 and
// 8; Free falls back to free() and Alloc to nothing when no allocator is set).
// All __cdecl. Callers push a size/pointer plus a tag (four ASCII characters
// such as 'ncon') and a memory group; the bodies read only the first argument
// of Alloc (the address-library signature row has one parameter, hence the
// variadic tail) and the pointer of Free; the extras are caller-cleaned.

#include <stddef.h>

// 0x0041E210: allocates through the FESL allocator (malloc when none is set); the handlers' operator new.
void *FUN_0041E210(size_t size);

namespace FESL
{

void *__cdecl Alloc(unsigned int size,
                    ...); // 0x0041CDF0; callers pass (size, tag, group)
void __cdecl Free(void *p,
                  unsigned int size); // 0x0041CE30 (2-arg form used by class operator delete)
void __cdecl Free(void *p, unsigned int tag, unsigned int group); // 0x0041CE30

} // namespace FESL
