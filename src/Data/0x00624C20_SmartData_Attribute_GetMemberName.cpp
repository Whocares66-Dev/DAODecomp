namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace GUI {
namespace GUICommunityFeatures {
struct tagFilterData;
}
}

namespace SmartData {
class InternalStorage {};
class ObserverNotification {};

class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    IndexedPointerMemberLookup lookup;
    void* GetMemberName(unsigned int key);
};
}

struct Stub {
    void* GetAddress_0xC();
};

// FUNCTION: 0x00624C20
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
