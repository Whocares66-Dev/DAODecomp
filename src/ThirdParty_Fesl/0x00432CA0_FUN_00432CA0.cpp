#include <stddef.h>
#include "Fesl/FeslAlloc.h"

namespace FESL {
void __cdecl Free(void* p, unsigned int size); // 0x0041CE30 (2-arg form used by operator delete)
}

class FeslUnknown_004311C0 {
public:
    virtual ~FeslUnknown_004311C0() throw() {}
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    static void operator delete(void* p, size_t size) { FESL::Free(p, (unsigned int)size); }
    int unk04;
    int unk08;
    int unk0C;
};

class FeslUnknown_0041D440 {
public:
    virtual ~FeslUnknown_0041D440() throw() {}
    virtual void vf04_b() = 0;
};

// Compiler-generated scalar deleting destructor of a 0x18-byte multiple-inheritance Fesl class.
class FeslUnknown_00432CA0 : public FeslUnknown_004311C0, public FeslUnknown_0041D440 {
public:
    FeslUnknown_00432CA0();
    virtual void vf04();
    virtual void vf08();
    virtual void vf04_b();
    char unk14;
    char pad15[3];
};

FeslUnknown_00432CA0::FeslUnknown_00432CA0() {}

// FUNCTION: 0x00432CA0 FeslUnknown_00432CA0::`scalar deleting destructor'
