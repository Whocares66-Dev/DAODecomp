#include "GASObjectInterface/MemberVisitor.h"

struct Target
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void SetMember(void *obj, int name, unsigned char flags);
};

struct MemberVisitor
{
    virtual void vf0();
    virtual void vf1();
    virtual void Visit(int name, int unused, unsigned char flags);
    Target *target;
    void *obj;
    unsigned char setFlags;
    unsigned char clearFlags;
};

// Applies the set/clear flag masks to a member and forwards it to the target.

namespace ECMemory
{
void __cdecl Free(void *p);
}

// From src/ThirdParty_Scaleform/0x00932020_FUN_00932020.cpp

// FUNCTION: 0x00932020
GASObjectInterface::MemberVisitor *GASObjectInterface::MemberVisitor::vfunction1(unsigned char flags)
{
    this->MemberVisitor::~MemberVisitor();
    if (flags & 1)
    {
        ECMemory::Free(this);
    }
    return this;
}

// From src/ThirdParty_Scaleform/0x00930980_FUN_00930980.cpp
// FUNCTION: 0x00930980
void MemberVisitor::Visit(int name, int unused, unsigned char flags)
{
    target->SetMember(obj, name, (unsigned char)((~clearFlags & flags) | setFlags));
}
