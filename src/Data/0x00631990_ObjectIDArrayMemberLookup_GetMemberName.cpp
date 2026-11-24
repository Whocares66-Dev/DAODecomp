#include "ECBase/ECString.h"
class ObjectIDArrayMemberLookup {
public:
    static void* __stdcall GetMemberName(void* array, unsigned int index);
};

// FUNCTION: 0x00631990
void* __stdcall ObjectIDArrayMemberLookup::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
