namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

struct Stub {
    void* GetAddress_0xC();
};

class LocString {
public:
    void* GetText();
};

class TlkString {};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetTextInto(void* out);
};
}

// FUNCTION: 0x005DDE30
template <>
void* SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    LocString* loc = (LocString*)((Stub*)this)->GetAddress_0xC();
    void* text = loc->GetText();
    ((std::wstring*)out)->operator=(*(std::wstring*)text);
    return out;
}
