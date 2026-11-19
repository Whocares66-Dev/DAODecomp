namespace String {
void __cdecl FromFloat(float* value, void* textOut);
}

namespace SmartData {
class NoMemberLookup {};
class CustomStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    T Get();
    void* GetTextInto(void* out);
};
}

// FUNCTION: 0x0073B340
template <>
void* SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    float v = Get();
    String::FromFloat(&v, out);
    return out;
}
