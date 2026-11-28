#pragma once
// Rec54: the address library's placeholder name for a 0x54-byte record that a
// std::vector copies: three strings (stride 0x54: allocate 0x007B1B50 `imul
// ecx, ecx, 0x54`, _Copy_opt<Rec54> 0x007B1C50 `add esi, 0x54`). Copy
// constructor 0x007B1AE0. No virtual functions. The real name and what the
// strings mean are not known from the exe: only the layout is declared.
#include "ECBase/ECString.h"

class Rec54
{
  public:
    Rec54(const Rec54 &src); // 0x007B1AE0, ret 4

    ECBase::ECString str00; // +0x00
    ECBase::ECString str1C; // +0x1C
    ECBase::ECString str38; // +0x38
};
typedef char Rec54_size[sizeof(Rec54) == 0x54 ? 1 : -1];
