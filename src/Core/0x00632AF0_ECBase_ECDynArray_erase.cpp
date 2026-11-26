#include "SmartData/ObserverNotification.h"
void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class A, class B> struct pair { A first; B second; pair(A a, B b) : first(a), second(b) {} };
template<class I, class O> O copy(I first, I last, O out);
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};

template<class T, class L, class S, class N> class Attribute {
public:
    virtual void unk0();
    virtual void unk1(int flag);
    int pad[3];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    std::pair<T*, T*> erase(T* a0, T* a1, T* a2, T* a3);
    T* first;
    T* last;
};
}

typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;

// FUNCTION: 0x00632AF0
std::pair<AttrBool*, AttrBool*> ECBase::ECDynArray<AttrBool>::erase(AttrBool* a0, AttrBool* a1, AttrBool* a2, AttrBool* a3)
{
    if (a0 == 0 || a0 != a2) {
        _invalid_parameter_noinfo();
    }
    if (a1 != a3) {
        AttrBool* r = std::copy<AttrBool*, AttrBool*>(a3, last, a1);
        AttrBool* end = last;
        for (AttrBool* p = r; p != end; p += 1) {
            p->unk1(0);
        }
        last = r;
    }
    return std::pair<AttrBool*, AttrBool*>(a0, a1);
}
