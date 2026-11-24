#include "ECBase/ECString.h"

namespace SmartData
{
    class IndexedPointerMemberLookup
    {
    public:
        int GetMemberId(void* name);
    };
}

// FUNCTION: 0x007268E0
int SmartData::IndexedPointerMemberLookup::GetMemberId(void* name)
{
    return ((ECBase::ECString*)name)->WideToLongSigned();
}
