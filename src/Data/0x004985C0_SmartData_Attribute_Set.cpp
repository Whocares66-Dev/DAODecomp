struct Stub {
    void TailCallVirtual_0xC(void* owner);
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
    int unk04[2];
    short value0C;
    void* Set(short value);
};
}

// FUNCTION: 0x004985C0
template <>
void* SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(short value)
{
    if (value0C != value) {
        value0C = value;
        ((Stub*)((char*)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
