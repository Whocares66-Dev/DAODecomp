// Candidate for 0x005E60E0 SmartData::Attribute<float,...>::GetTextInto.

namespace std {
class wstring {
public:
    int pad[7];
};
}

struct Stub {
    float GetFloat_0xC();
};

namespace String {
void __cdecl FromFloat(float* value, void* textOut);
}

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

// FUNCTION: 0x005E60E0
template <>
void* SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    float f = ((Stub*)this)->GetFloat_0xC();
    String::FromFloat(&f, out);
    return out;
}
