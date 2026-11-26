#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "SmartData/ObserverNotification.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
class TlkString {};
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0; T* first; T* last;
    unsigned size() const { return first ? (unsigned)(last-first) : 0; }
    T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};


extern int g_nullAttribute;
class IndexedMemberLookup {
public:
    template<class T> static __forceinline void* FindMember(T* array, unsigned index) {
        if (array->size() > index) return &(*array)[index];
        return &g_nullAttribute;
    }
};
template<class T, class L, class S, class N> class Attribute : public IAttribute {
public:
    int unk4[12];
    T* GetAddress();
    void* FindMember(unsigned key);
};
}
typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> TlkAttribute;
typedef ECBase::ECDynArray<TlkAttribute> TlkArray;
// FUNCTION: 0x006F0DC0
template<> void* SmartData::Attribute<TlkArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned key) {
    return IndexedMemberLookup::FindMember(GetAddress(), key);
}
