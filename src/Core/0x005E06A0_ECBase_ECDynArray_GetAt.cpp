namespace SmartData {
struct Attribute {
    int pad[4];
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

#include "ECBase/ECDynArray.h"


// FUNCTION: 0x005E06A0
void* ECBase::ECDynArray<SmartData::Attribute>::GetAt(unsigned int index)
{
    return index < size() ? &(*this)[index] : &s_default;
}
