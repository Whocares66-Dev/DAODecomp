namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

namespace ECBase {
class ECString {};
}

namespace SmartData {
class NoMemberLookup {};
class ExternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    std::wstring* Get();
    void* GetTextInto(void* out);
};
}

// FUNCTION: 0x00696800
template <>
void* SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    std::wstring* s = Get();
    ((std::wstring*)out)->operator=(*s);
    return out;
}
