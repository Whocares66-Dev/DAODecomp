#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
class MapLocation;
namespace ECBase {

template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& ElementAt(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    __forceinline T* GetOrDefault(unsigned i) {
        if (first != 0) {
            if (i < size()) return &ElementAt(i);
        }
        return &s_default;
    }
};
}
namespace SmartData {
template<class T> class Attribute {
public:
    T* GetAddress_0xC();
};
}
class MapLocation {
public:
    char pad0[0x130];
    SmartData::Attribute<ECBase::ECString> tag;
};
class MapObject {
public:
    char pad0[0xd0];
    SmartData::Attribute<ECBase::ECDynArray<MapLocation*> > locations;
    bool FindPinIndexByTag(const ECBase::ECString& tag, unsigned* outIndex);
};
// FUNCTION: 0x007C5F40
bool MapObject::FindPinIndexByTag(const ECBase::ECString& tag, unsigned* outIndex)
{
    bool found = false;
    if (outIndex != 0) {
        ECBase::ECDynArray<MapLocation*>* v = locations.GetAddress_0xC();
        unsigned count = v->size();
        for (unsigned i = 0; i < count; ++i) {
            found = const_cast<ECBase::ECString&>(tag).operator==(*(*v->GetOrDefault(i))->tag.GetAddress_0xC());
            if (found) {
                *outIndex = i;
                found = true;
                break;
            }
        }
    }
    return found;
}
