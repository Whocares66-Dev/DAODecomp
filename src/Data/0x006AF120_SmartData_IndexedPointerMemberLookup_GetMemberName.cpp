#include "ECBase/ECString.h"
namespace ECBase {
template<class T> class ECDynArray;
}
class EffectGUIInfo;

namespace SmartData {
template<class T> class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x006AF120
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo*>>::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
