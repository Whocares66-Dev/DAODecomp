#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {


template <class T> T ECDynArray<T>::s_default;

}

class MapLocation;

namespace SmartData {
class NoMemberLookup {}; class PointerMemberLookup {}; class IndexedPointerMemberLookup {};
class InternalStorage {}; 
template<class T, class L=NoMemberLookup, class S=InternalStorage, class N=ObserverNotification>
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void Set(T value);
    T* Get();
};
}
class MapLocation {
public:
    char pad0[0x158];
    SmartData::Attribute<ECBase::ECString> areaTag;
};

class MapObject {
public:
    char pad0[0xD0];
    SmartData::Attribute<ECBase::ECDynArray<MapLocation*>, SmartData::IndexedPointerMemberLookup> locations;
    char pad1[0x16C - 0xD0 - 4];
    SmartData::Attribute<MapLocation*, SmartData::PointerMemberLookup> playerLocation;
    bool SetPlayerLocationByArea(const ECBase::ECString& areaTag);
};

// FUNCTION: 0x007C5D60
bool MapObject::SetPlayerLocationByArea(const ECBase::ECString& areaTag)
{
    bool found = false;
    ECBase::ECDynArray<MapLocation*>* arr = locations.Get();
    unsigned count = arr->size();
    for (unsigned i = 0; i < count; ++i) {
        found = const_cast<ECBase::ECString&>(areaTag).operator==(*(*arr->GetOrDefault(i))->areaTag.Get());
        if (found) {
            playerLocation.Set(*arr->GetOrDefault(i));
            found = true;
            break;
        }
    }
    return found;
}
