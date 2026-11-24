#include "ECBase/ECString.h"
namespace SmartData {
class IndexedMemberLookup {
public:
    static void* __stdcall GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x0062BA80
void* __stdcall SmartData::IndexedMemberLookup::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
