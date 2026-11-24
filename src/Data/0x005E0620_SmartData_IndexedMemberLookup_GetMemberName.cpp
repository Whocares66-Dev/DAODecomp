#include "ECBase/ECString.h"
#include <windows.h>

namespace SmartData {
class IndexedMemberLookup {
public:
    static void* __stdcall GetMemberName(void* array, int index);
};
}

// FUNCTION: 0x005E0620
void* __stdcall SmartData::IndexedMemberLookup::GetMemberName(void* array, int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
