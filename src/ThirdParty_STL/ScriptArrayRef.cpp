#include "../../include/ScriptArrayRef.h"

void* __cdecl operator_new(unsigned int size);

// From src/ThirdParty_STL/0x00A2DFD0_ScriptArrayRef_ScriptArrayRef.cpp
// FUNCTION: 0x00A2DFD0
ScriptArrayRef::ScriptArrayRef(void* vector) : elements(vector) {
    try {
    int* p = (int*)operator_new(4);
    if (p != 0) *p = 1;
    else p = 0;
    refCount = p;
} catch (...) { throw; }
}
