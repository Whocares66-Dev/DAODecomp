struct Stub {
    void TailCallVirtual_0xC(void* p);
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    unsigned char value;
    void* Set(unsigned char v);
};
}

// FUNCTION: 0x007358C0
template <>
void* SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(unsigned char v)
{
    if (value != v) {
        value = v;
        ((Stub*)((char*)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
