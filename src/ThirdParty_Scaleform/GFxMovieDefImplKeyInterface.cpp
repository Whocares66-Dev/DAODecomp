#include "../../include/GFxMovieDefImplKeyInterface.h"

unsigned __fastcall FUN_00917DE0(unsigned char* p);

__forceinline int compare(int a, int b) {
    if (*(int*)(a+0x10) == *(int*)(b+0x10) && ((GFxMovieDefImplKeyInterface*)*(int*)(a+0x14))->FUN_00917E00(*(int*)(b+0x14))) return 1;
    return 0;
}

// From src/ThirdParty_Scaleform/0x00917E60_FUN_00917E60.cpp
// FUNCTION: 0x00917E60
unsigned int GFxMovieDefImplKeyInterface::vfunction5(unsigned char* p) {
    unsigned int value = *(unsigned int*)(p + 0x10);
    unsigned int result = FUN_00917DE0(*(unsigned char**)(p + 0x14));
    return result ^ (value >> 7) ^ value;
}

// From src/ThirdParty_Scaleform/0x00917E80_FUN_00917E80.cpp
// FUNCTION: 0x00917E80
bool GFxMovieDefImplKeyInterface::vfunction6(int param1, int* param2) {
    if (this != (GFxMovieDefImplKeyInterface*)*param2) return false;
    int result = compare(param1, param2[1]); return *(bool*)&result;
}

GFxMovieDefImplKeyInterface g_GFxMovieDefImplKeyInterface;
