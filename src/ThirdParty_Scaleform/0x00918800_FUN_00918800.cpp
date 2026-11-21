#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)


struct RefData { int unk0; int unk4; volatile LONG refs; };
struct Value {
    int unk0; RefData* unk4; int unk8; GRefCountBaseImpl* unkC;
    Value(const Value& other);
};

// Copies a value and increments its referenced objects as needed.
// FUNCTION: 0x00918800
Value::Value(const Value& other)
{
    unk0 = other.unk0;
    unk4 = other.unk4;
    InterlockedExchangeAdd(&unk4->refs, 1);
    unk8 = other.unk8;
    unkC = other.unkC;
    if (!unk8 && unkC)
        unkC->AddRef();
}
