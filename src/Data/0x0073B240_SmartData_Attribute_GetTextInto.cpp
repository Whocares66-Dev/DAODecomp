namespace std {
class wstring {
public:
    int pad[7];
};
}

struct Stub {
    unsigned char GetByte_0xC();
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

void __cdecl ConvertBoolToString(const unsigned char* value, void* outString);

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetTextInto(void* out);
};
}

// FUNCTION: 0x0073B240
template <>
void* SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    unsigned char b = ((Stub*)this)->GetByte_0xC();
    SmartData::ConvertBoolToString(&b, out);
    return out;
}
