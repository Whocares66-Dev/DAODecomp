namespace String {
void __cdecl IntToText(int* value, void* out);
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int Get();
    void* GetTextInto(void* out);
};
}

// FUNCTION: 0x00413400
template <>
void* SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    int value = Get();
    String::IntToText(&value, out);
    return out;
}
