#include "GFxMovieDefImplKeyInterface.h"

unsigned __fastcall FUN_00917DE0(unsigned char *p);

__forceinline int compare(int a, int b) {
  if (*(int *)(a + 0x10) == *(int *)(b + 0x10) &&
      ((GFxMovieDefImplKeyInterface *)*(int *)(a + 0x14))
          ->FUN_00917E00(*(int *)(b + 0x14)))
    return 1;
  return 0;
}

// From src/ThirdParty_Scaleform/0x00917E60_FUN_00917E60.cpp
// FUNCTION: 0x00917E60
size_t GFxMovieDefImplKeyInterface::GetHashCode(
    GFxResourceKey::KeyHandle hdata) const {
  unsigned char *p = (unsigned char *)hdata;
  unsigned int value = *(unsigned int *)(p + 0x10);
  unsigned int result = FUN_00917DE0(*(unsigned char **)(p + 0x14));
  return result ^ (value >> 7) ^ value;
}

// From src/ThirdParty_Scaleform/0x00917E80_FUN_00917E80.cpp
// FUNCTION: 0x00917E80
bool GFxMovieDefImplKeyInterface::KeyEquals(GFxResourceKey::KeyHandle hdata,
                                            const GFxResourceKey &other) {
  int param1 = (int)hdata;
  if (this != other.GetKeyInterface())
    return false;
  int result = compare(param1, (int)other.GetKeyData());
  return *(bool *)&result;
}

GFxMovieDefImplKeyInterface g_GFxMovieDefImplKeyInterface;
