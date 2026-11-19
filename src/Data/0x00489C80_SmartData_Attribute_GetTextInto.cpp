struct Stub {
    unsigned char GetByte_0xC();
};

void __cdecl FormatBoolToWString(bool* value, void* out);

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

// FUNCTION: 0x00489C80
template <>
void* SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    unsigned char b = ((Stub*)this)->GetByte_0xC();
    FormatBoolToWString((bool*)&b, out);
    return out;
}
