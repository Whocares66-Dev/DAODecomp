#include "../../include/CSpeedTreeAllocator.h"

void __cdecl operator delete(void*);

// From src/ThirdParty_SpeedTree/0x0052BE40_FUN_0052BE40.cpp
// FUNCTION: 0x0052BE40
CSpeedTreeAllocator* CSpeedTreeAllocator::DeletingDestructor(unsigned char flags) {
    this->CSpeedTreeAllocator::~CSpeedTreeAllocator();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
