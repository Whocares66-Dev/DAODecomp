#include "../../include/GASObjectInterface/MemberVisitor.h"

namespace ECMemory {
void __cdecl Free(void* p);
}

// From src/ThirdParty_Scaleform/0x00932020_FUN_00932020.cpp
// FUNCTION: 0x00932020
GASObjectInterface::MemberVisitor* GASObjectInterface::MemberVisitor::vfunction1(unsigned char flags) {
    this->MemberVisitor::~MemberVisitor();
    if (flags & 1) {
        ECMemory::Free(this);
    }
    return this;
}
