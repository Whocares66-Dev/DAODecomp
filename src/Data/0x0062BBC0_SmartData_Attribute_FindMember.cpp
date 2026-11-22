#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk00;
    T* first;
    T* last;
    unsigned size() const { return first ? last-first : 0; }
    T& operator[](unsigned index) {
        if (index >= size()) _invalid_parameter_noinfo();
        return first[index];
    }
};
}
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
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
    int unk04[2];
    T value;
    T* Get();
    void* FindMember(unsigned token);
};
}
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttribute;
typedef ECBase::ECDynArray<IntAttribute> IntArray;
// FUNCTION: 0x0062BBC0
template<> void* SmartData::Attribute<IntArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned token) {
    return IndexedMemberLookup::FindMember(Get(), token);
}

