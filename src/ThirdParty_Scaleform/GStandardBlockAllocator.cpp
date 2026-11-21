#include "../../include/GStandardBlockAllocator.h"

void* __cdecl memset(void* dst, int value, size_t count);

// From src/ThirdParty_Scaleform/0x0041AA50_FUN_0041AA50.cpp
// FUNCTION: 0x0041AA50
void GStandardBlockAllocator::Free(void* block)
{
    VirtualFree(block, 0, MEM_RELEASE);
}

// From src/ThirdParty_Scaleform/0x0041AA70_FUN_0041AA70.cpp
// FUNCTION: 0x0041AA70
void* GStandardBlockAllocator::Allocate(unsigned int size) {
    return VirtualAlloc(0, size, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
}

// From src/ThirdParty_Scaleform/0x0041AA90_FUN_0041AA90.cpp
// FUNCTION: 0x0041AA90
void* __stdcall GStandardBlockAllocator::FUN_0041AA90(void* address, SIZE_T size)
{
    return VirtualAlloc(address, size, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
}

// From src/ThirdParty_Scaleform/0x0041B2F0_FUN_0041B2F0.cpp
// FUNCTION: 0x0041B2F0
GStandardBlockAllocator::GStandardBlockAllocator() {
    memset(&data[0], 0, 0x40);
}

