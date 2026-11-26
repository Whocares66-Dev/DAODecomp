#include <Fesl/Allocator.h>

// Tail-call wrapper forwarding to Fesl::Allocator::Init.
// FUNCTION: 0x0042C040
void FUN_0042C040(void* (__cdecl* allocFn)(unsigned size, const char* what, int flags),
                  void (__cdecl* freeFn)(void* p, int flags)) {
    Fesl::Allocator::Init(allocFn, freeFn);
}
