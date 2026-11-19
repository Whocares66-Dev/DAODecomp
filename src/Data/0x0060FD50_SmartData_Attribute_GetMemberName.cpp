struct Stub {
    void* GetAddress_0xC();
};

namespace GUI {
class HighlightInfo {};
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

template <class T, template <class> class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x0060FD50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::HighlightInfo*>>* lookup =
        (SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::HighlightInfo*>>*)((char*)this + 0xc);
    return lookup->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
