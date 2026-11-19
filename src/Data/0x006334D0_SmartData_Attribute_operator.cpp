struct Stub {
    char GetByte_0xC();
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
};
}

// FUNCTION: 0x006334D0
bool operator==(SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>& a,
                SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>& b)
{
    char x = ((Stub*)&a)->GetByte_0xC();
    char y = ((Stub*)&b)->GetByte_0xC();
    return x == y;
}
