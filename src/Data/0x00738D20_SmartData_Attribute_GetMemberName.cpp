namespace GUI {
class AppearanceSliderGroup {};
}
namespace ECBase {
template <class T>
class ECDynArray {};
}

struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00[3];
    IndexedPointerMemberLookup<T> lookup;
    void* GetMemberName(unsigned int index);
};
}

// FUNCTION: 0x00738D20
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::AppearanceSliderGroup*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), index);
}
