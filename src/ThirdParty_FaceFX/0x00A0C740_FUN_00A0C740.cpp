#include "OC3Ent/Face/FxAnimCurve.h"

inline void* operator new(unsigned int, void* p) { return p; }
void operator delete(void*, void*);

// Constructs an FxAnimCurve in caller-provided storage with placement cleanup on failure.
// FUNCTION: 0x00A0C740
void FUN_00A0C740_Construct(void* p) {
    new (p) OC3Ent::Face::FxAnimCurve;
}
