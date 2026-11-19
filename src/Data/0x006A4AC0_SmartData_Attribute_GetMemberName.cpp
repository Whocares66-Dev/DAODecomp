class Equipment;

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* container, unsigned int index);
};

class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* Get();
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x006A4AC0
template <>
void* SmartData::Attribute<Equipment*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return ((SmartData::IndexedPointerMemberLookup*)((char*)this + 0xc))->GetMemberName(Get(), key);
}
