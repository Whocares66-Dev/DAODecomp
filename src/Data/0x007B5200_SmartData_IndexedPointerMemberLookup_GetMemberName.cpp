#include "ECBase/ECString.h"
namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, int index);
};
}

// FUNCTION: 0x007B5200
void* SmartData::IndexedPointerMemberLookup::GetMemberName(void* array, int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
