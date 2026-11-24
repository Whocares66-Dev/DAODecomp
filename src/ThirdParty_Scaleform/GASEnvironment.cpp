#include "../../include/GASEnvironment.h"
#define unk28 values.values[0].type
#define unk38 values.values[1].type
#define unk48 values.values[2].type
#define unk58 values.values[3].type
#define unk68 array.data
#define unk6c array.size
#define unk70 array.capacity
#define unka8 other.data
#define unkac other.size
#define unkb0 other.capacity
#define unkb4 entries.data
#define unkb8 entries.size
#define unkbc entries.capacity
#define unkc0 value.value.type
#define unkd8 data.data
#define unkdc data.size
#define unke0 data.capacity
// From src/ThirdParty_Scaleform/0x00930CF0_FUN_00930CF0.cpp
// FUNCTION: 0x00930CF0
bool GASEnvironment::IsVerboseActionErrors() const {
    typedef void* (__thiscall *Method)(void*);
    void* object = unk74;
    void* result = ((Method)(*(void***)object)[16])(object);
    return *((char*)result + 0xe8) == 0;
}

// From src/ThirdParty_Scaleform/0x0096C8C0_FUN_0096C8C0.cpp
// FUNCTION: 0x0096C8C0
GASEnvironment* GASEnvironment::vfunction1(unsigned char flags)
{
    this->GASEnvironment::~GASEnvironment();
    if (flags & 1) {
        GMemory::Free(this);
    }
    return this;
}

