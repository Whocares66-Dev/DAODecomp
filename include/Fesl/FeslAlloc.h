#pragma once
// FESL::Alloc / FESL::Free: the FESL library's allocation front ends, over the
// allocator object whose pointer is at 0x00C1D9E0 (Fesl::Allocator slots 7 and
// 8; Free falls back to free() and Alloc to nothing when no allocator is set).
// All __cdecl. Alloc takes a size, a tag (four ASCII characters such as 'ncon')
// and a memory group and reads only the size; its malloc fallback is a normal
// call, not a sibling jump, because the argument blocks differ in size. Callers
// of Free push a pointer and a size, or a pointer, tag and group; it reads only
// the pointer (hence its variadic tail); the extras are caller-cleaned.

#include <stddef.h>

// 0x0041E210: allocates through the FESL allocator (malloc when none is set); the handlers' operator new.
void *FUN_0041E210(size_t size);

namespace FESL
{

void *__cdecl Alloc(unsigned int size, int tag, int group); // 0x0041CDF0
void __cdecl Free(void *p, unsigned int size, ...); // 0x0041CE30; callers pass (p, size) or (p, tag, group)

} // namespace FESL
