namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
};
}

class TlkString {};

class LocString {
public:
    bool operator==(const LocString& other) const;
};

struct Stub {
    void* GetAddress_0xC();
};

// FUNCTION: 0x006F0C40
bool operator==(const SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>& a, void* b)
{
    return ((LocString*)((Stub*)(void*)&a)->GetAddress_0xC())->operator==(*(const LocString*)((Stub*)b)->GetAddress_0xC());
}
