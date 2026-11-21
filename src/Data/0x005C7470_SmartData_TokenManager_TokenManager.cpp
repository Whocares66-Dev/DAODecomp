#include <intrin.h>
void __cdecl operator_delete(void* p);

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n = 0);
    ~vector();
    void push_back(const T& v);
    unsigned int pad[4];
};
template<class T> class list {
public:
    int pad0[4];
    void _Tidy();
};
}

struct Al { };
class HashTmp {
public:
    void FUN_0040ADE0(unsigned char* a, char* b);
    __forceinline void Init(unsigned char& x, unsigned char& y) {
        FUN_0040ADE0(&x, (char*)&y);
        _ReadWriteBarrier();
    }
    int unk0;
    std::list<int> list;
    void* buf;
    unsigned int s1;
    unsigned int s2;
    int pad[2];
    unsigned int t1;
    unsigned int t2;
    HashTmp() {
        unsigned char b, a;
        Init(a, *(&b + 1));
        t1 = 0;
        t2 = 0;
    }
    ~HashTmp() {
        if (buf) operator_delete(buf);
        buf = 0;
        s1 = 0;
        s2 = 0;
        list._Tidy();
    }
};

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
class SmartObject {
public:
    SmartObject();
    ~SmartObject();
    int pad0[0x58 / 4];
};

template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(HashTmp& value);
    ~Attribute();
    int pad0[(0x3c) / 4];
};

class TokenManager {
public:
    TokenManager();
    virtual void* GetName();
    Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> TokenManager_data;
    std::vector<void*> lookups;
    SmartObject placeholder;
};
}

// FUNCTION: 0x005C7470
SmartData::TokenManager::TokenManager()
    : TokenManager_data(HashTmp()), lookups(0)
{
    void* q = &TokenManager_data;
    lookups.push_back(q);
}
