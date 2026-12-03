#pragma once
// Rec40: the address library's placeholder name for a 0x40-byte record that a
// std::vector copies: two strings, a dword and a float (stride 0x40:
// _Copy_opt<Rec40> 0x007B1BB0 `add esi, 0x40`). Copy constructor 0x007B19F0. No
// virtual functions. The real name and what the fields mean are not known from
// the exe (no string, no caller names them): only the layout is declared.
#include "ECBase/ECString.h"
#include <stddef.h>

class Rec40
{
  public:
    Rec40(const Rec40 &src); // 0x007B19F0, ret 4

    ECBase::ECString str00; // +0x00
    ECBase::ECString str1C; // +0x1C
    int value38;            // +0x38
    float value3C;          // +0x3C
};
typedef char Rec40_off_value38[offsetof(Rec40, value38) == 0x38 ? 1 : -1];
typedef char Rec40_size[sizeof(Rec40) == 0x40 ? 1 : -1];
