#pragma once

// ECMemory, the engine allocator namespace: the free functions 0x00413xxx and
// 0x004B8xxx..0x004B93xx, A28600. Signatures are those of the matched
// definitions in src/Core (each compiles to its function's bytes). Free
// (0x004B9080) is declared in ECMemory.h.
namespace ECBase
{
class ECString;
}

namespace ECMemory
{
void *__cdecl ReallocateOrAllocate(void *ptr, unsigned int size); // 0x004136A0
void *__cdecl AllocateSwapped(int poolId, unsigned int size);     // 0x004136D0
void *__cdecl AllocateInPool(unsigned int size, int poolId, const wchar_t *file,
                             int line); // 0x00413700
// The pool ID stack uses thread-local storage.
unsigned int __cdecl GetCurrentPoolId();                                                           // 0x004B8AF0
void __cdecl PushPoolId(unsigned int id);                                                          // 0x004B8B20
void __cdecl PopPoolId(unsigned int id);                                                           // 0x004B8B60
void SetPoolFallback(bool enabled);                                                                // 0x004B8BE0
bool __cdecl EnsureInitialized();                                                                  // 0x004B8DA0
unsigned int __cdecl GetBlockSize(void *ptr);                                                      // 0x004B90C0
bool __cdecl Statistics(unsigned int *used, unsigned int *size, const wchar_t **name, int poolId); // 0x004B9140
void __cdecl FreeSubPool(unsigned int id);                                                         // 0x004B9220
void *__cdecl Allocate(unsigned int size, int param2);                                             // 0x004B92C0
void *__cdecl Reallocate(void *ptr, unsigned int size);                                            // 0x004B9370
bool __cdecl AllocateSubPools(int a, int b, int *idA, int *idB,
                              const ECBase::ECString *name); // 0x00A28600
} // namespace ECMemory
