namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

struct Stub {
    void TailCallVirtual_0xC(void* self);
};

namespace ECBase {
class ECString {
public:
    bool operator!=(const ECString& other) const;
};
}

namespace SmartData {
class NoMemberLookup {};
class ExternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00[3];
    void* value0C;
    void* Set(void* value);
};
}

// FUNCTION: 0x00696730
template <>
void* SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::Set(void* value)
{
    if (((ECBase::ECString*)value0C)->operator!=(*(ECBase::ECString*)value))
    {
        ((std::wstring*)value0C)->operator=(*(std::wstring*)value);
        ((Stub*)((char*)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
