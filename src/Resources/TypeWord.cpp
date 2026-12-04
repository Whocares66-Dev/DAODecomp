#include "Gff4/TypeWord.h"

// From src/Resources/0x004D9480_Gff4_TypeWord_IsGenericReference.cpp
// FUNCTION: 0x004D9480
inline __declspec(noinline) int Gff4::TypeWord::IsGenericReference() const
{
    bool flag = ((value >> 0x1d) & 1) != 0;
    unsigned int lo = value & 0xffff;
    if (flag)
    {
        if (lo == 0xffff)
        {
            return 1;
        }
    }
    return 0;
}

int dao_emit_TypeWord_IsGenericReference(const Gff4::TypeWord *tw)
{
    return tw->IsGenericReference();
}
