class ECStandIn {};

namespace std {
class wstring {
public:
    int pad[7];
};
}

struct Stub {
    void TailCallVirtual_0xC(void* p);
};

bool FUN_00406C80(void* a, void* b);

namespace SmartData {
class IAttribute {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
}

namespace ECBase {
template <class K>
class ECHashParams {};

template <class K, class V, class P>
class ECHashMap {
public:
    int pad[8];
    ECHashMap& operator=(void* other);
};
}

namespace SmartData {
template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00[3];
    void* Set(void* value);
};
}

// FUNCTION: 0x00413550
template <>
void* SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int>>, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(void* value)
{
    void* m = (char*)this + 0xc;
    if (FUN_00406C80(m, value))
    {
        if (m != value)
            ((ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int>>*)m)->operator=(value);
        ((Stub*)((char*)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
