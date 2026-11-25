#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
extern "C" int __cdecl atexit(void (__cdecl* func)(void));



// FUNCTION: 0x005D6400
template<>
void* __stdcall SmartData::ExplicitObjectIDMemberLookup<unsigned int>::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
