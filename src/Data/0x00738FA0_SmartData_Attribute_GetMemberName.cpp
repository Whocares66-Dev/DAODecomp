struct Stub {
    void* GetAddress_0xC();
};

namespace GUI {
template <class T>
class AppearanceSlider {};
}

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
class InternalStorage {};
class ObserverNotification {};

template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};

class IndexedPointerMemberLookupBase {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int index);
};
}

// FUNCTION: 0x00738FA0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float>*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::AppearanceSlider<float>*>>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return ((SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::AppearanceSlider<float>*>>*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), index);
}
