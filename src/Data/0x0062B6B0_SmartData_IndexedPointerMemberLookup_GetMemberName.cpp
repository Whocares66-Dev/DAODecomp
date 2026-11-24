#include "ECBase/ECString.h"
class AbilityInstance;
namespace ECBase {
template<class T> class ECDynArray;
}

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x0062B6B0
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityInstance*> >::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
