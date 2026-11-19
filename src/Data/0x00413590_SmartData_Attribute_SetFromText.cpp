namespace std {
class list {
public:
    void _Tidy() throw();
    ~list() { _Tidy(); }
    int pad[4];
    void* first;
    int last;
    int end;
};
}

struct Stub {
    void* GetAddress_0xC();
};

namespace ECMemory {
void __cdecl operator_delete(void* p);
}

class ECSetFromTextHolder {
public:
    ECSetFromTextHolder(void* addr);
    int head;
    std::list list;
    int tail[4];
};

namespace SmartData {
class IAttribute;
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
}

namespace ECBase {
template <class K> class ECHashParams {};
template <class K, class V, class P> class ECHashMap {};
}

namespace SmartData {
template <class T, class L, class S, class N>
class Attribute {
public:
    static void MembersFromString(void* text, void* out);
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf54(void* v);
    void SetFromText(void* text);
};
}

namespace ECMemory {
}

// FUNCTION: 0x00413590
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int>>, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECSetFromTextHolder h(((Stub*)this)->GetAddress_0xC());
    MembersFromString(text, &h);
    this->vf54(&h);
    if (h.list.first != 0)
    {
        ECMemory::operator_delete(h.list.first);
    }
    h.list.first = 0;
    h.list.last = 0;
    h.list.end = 0;
}
