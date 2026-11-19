namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    unsigned int Get();
    void* GetTextInto(void* out);
};
}

void __cdecl FormatUIntToWString(unsigned int* value, void* outString);

// FUNCTION: 0x004B1BC0
template <>
void* SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    unsigned int v = Get();
    FormatUIntToWString(&v, out);
    return out;
}
