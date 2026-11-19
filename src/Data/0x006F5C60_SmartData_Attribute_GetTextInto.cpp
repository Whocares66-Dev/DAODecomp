namespace std {
template <class T>
class numpunct {
public:
    unsigned short vfunction2();
};
}

namespace Convert {
void __cdecl Uint16ToString(unsigned short* value, void* outString);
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

// FUNCTION: 0x006F5C60
template <>
void* SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    unsigned int local = ((std::numpunct<wchar_t>*)this)->vfunction2();
    Convert::Uint16ToString((unsigned short*)&local, out);
    return out;
}
