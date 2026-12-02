#include "CResLST.h"

extern "C" char *__cdecl strncpy(char *dst, const char *src, unsigned int count);

struct LstTagHolder
{
    ECBase::ECString s;
    LstTagHolder() : s(L"LST ")
    {
    }
};

// From src/Resources/0x006FA260_CResLST_CResLST.cpp
// FUNCTION: 0x006FA260
CResLST::CResLST(ResRef *arg) : CResGFF(0x814, LstTagHolder().s, arg)
{
    strncpy((char *)this + 0x58, "LST ", 4);
}
