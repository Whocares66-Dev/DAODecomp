#include "Online/DatedRecord.h"  // verified class header (tools/adopt.py)
namespace Online {  }

namespace SmartData {
struct NoMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };
template<class T, class A, class B, class C> class Attribute {
public:
    int pad0;
};
typedef Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> AttrBool;
}

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> struct PtrPair { T* a; T* b; };
template<class T> class ECDynArray {
public:
    PtrPair<T> erase(T* a0, T* a1, T* a2, T* a3);
};
}

namespace std {
template<class T> class vector {
public:
    int pad0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    void clear() {
        T* l = _Mylast;
        if (_Myfirst > l) {
            _invalid_parameter_noinfo();
        }
        T* f = _Myfirst;
        if (f > _Mylast) {
            _invalid_parameter_noinfo();
        }
        ((ECBase::ECDynArray<SmartData::AttrBool>*)this)->erase((SmartData::AttrBool*)this, (SmartData::AttrBool*)f, (SmartData::AttrBool*)this, (SmartData::AttrBool*)l);
    }
};
}

// FUNCTION: 0x00633180 std::vector<?>::clear
template class std::vector<Online::DatedRecord >;
