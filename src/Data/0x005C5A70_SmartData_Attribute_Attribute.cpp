#include <stddef.h>

void __cdecl operator delete(void*) throw();

namespace std {
template<class T>
class list {
public:
    void _Tidy() throw();
    __forceinline ~list() { _Tidy(); }
    int pad[4];
};

template<class T>
class vector {
public:
    T* first;
    T* last;
    T* end;

    __forceinline ~vector()
    {
        if (first)
            operator delete(first);
        first = 0;
        last = 0;
        end = 0;
    }
};
}

namespace ECBase {
template<class T> class ECHashParams {};

template<class K, class V, class P>
class ECHashMap {
public:
    int unk0;
    std::list<int> members;
    std::vector<void*> buckets;

    __forceinline ~ECHashMap() {}
};
}

namespace Messages {
class Observable {
public:
    virtual ~Observable();
    int pad[1];
};
}

namespace SmartData {
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute() {}
};

class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification : public Messages::Observable {};

template<class T, class L, class S, class N>
class Attribute : public IAttribute, public T, public N {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
}

// FUNCTION: 0x005C5A70
template<>
SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
