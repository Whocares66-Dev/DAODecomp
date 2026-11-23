#include "../../include/GFxImageFileKeyInterface.h"

struct HashInput { unsigned* data; unsigned size; };

int __stdcall FUN_0090F0D0(const unsigned* data, unsigned value, unsigned seed);

__forceinline HashInput ReadHashInput(unsigned* p) { HashInput r; r.size = *p & 0x7fffffff; r.data = p + 3; return r; }

struct Key { char* value; };

struct FUN_0090DA20_Type { char* value; bool Compare(const Key& other) const; };

__forceinline int CompareKeys(int a, int* b) {
    if (*(int*)(a + 0x10) == *(int*)((char*)b + 0x10) && *(int*)(a + 0x14) == *(int*)((char*)b + 0x14) && ((FUN_0090DA20_Type*)(*(int*)(a + 0x18) + 0x18))->Compare(*(Key*)(*(int*)((char*)b + 0x18) + 0x18))) return 1;
    return 0;
}

// From src/ThirdParty_Scaleform/0x0097AE40_FUN_0097AE40.cpp
// FUNCTION: 0x0097AE40
unsigned GFxImageFileKeyInterface::vfunction5(void* handle)
{
    int param_1 = (int)handle;
    unsigned* image = *(unsigned**)(param_1 + 0x18);
    unsigned* key = *(unsigned**)((char*)image + 0x18);
    HashInput input = ReadHashInput(key);
    unsigned hash = FUN_0090F0D0(input.data, input.size, 0x1505);
    unsigned value = *(unsigned*)(param_1 + 0x14) ^ *(unsigned*)(param_1 + 0x10);
    return (value >> 7) ^ *(unsigned*)((char*)image + 0x10) ^ value ^ hash;
}

// From src/ThirdParty_Scaleform/0x0097AE80_FUN_0097AE80.cpp
// FUNCTION: 0x0097AE80
unsigned char GFxImageFileKeyInterface::vfunction6(void* handle, int* param_2) {
    int param_1 = (int)handle;
    if (this != (GFxImageFileKeyInterface*)*param_2) return false;
    return CompareKeys(param_1, (int*)param_2[1]);
}

// From src/ThirdParty_Scaleform/0x0097AED0_FUN_0097AED0.cpp
// FUNCTION: 0x0097AED0
int __stdcall GFxImageFileKeyInterface::vfunction7(void* p) {
    return *reinterpret_cast<int*>(*reinterpret_cast<int*>(static_cast<char*>(p) + 0x18) + 0x18) + 0x0C;
}

GFxImageFileKeyInterface g_GFxImageFileKeyInterface;
