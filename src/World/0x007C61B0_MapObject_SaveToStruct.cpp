#include "CGameObject.h"
#include "ECBase/ECString.h"
#include <vector>

namespace Gff4 {
struct BlockRef {
    void* a;
    unsigned b, c;
    BlockRef GetStructListField(unsigned id);
    BlockRef GetStructListElement(unsigned index);
    void ResizeList(unsigned count);
    void SetStringById(unsigned id, void* value);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& At(unsigned index) {
        if (index < size()) return (*this)[index];
        return s_default;
    }
};
}

class MapLocation;
namespace SmartData {
class IndexedPointerMemberLookup;
class PointerMemberLookup;

template<class T> class Attribute<T, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad0[3];
    T value;
    T& Get();
};
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad0[3];
    ECBase::ECString value;
    ECBase::ECString& Get();
};
template<> class Attribute<MapLocation*, PointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    MapLocation* Get();
};
}

using SmartData::Attribute;
using SmartData::IndexedPointerMemberLookup;
using SmartData::NoMemberLookup;
using SmartData::PointerMemberLookup;
using SmartData::InternalStorage;
using SmartData::ObserverNotification;
typedef Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> StringAttribute;
class MapLocation : public CGameObject {
public:
    char pad18[0x158 - sizeof(CGameObject)];
    StringAttribute areaTag;
};
class MapTravelPoint {
public:
    void WriteToSave(void* writer);
};
class MapObject : public CGameObject {
public:
    char pad18[0xA8 - sizeof(CGameObject)];
    StringAttribute tag;
    Attribute<ECBase::ECDynArray<MapLocation*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> locations;
    char padEC[0x10];
    Attribute<ECBase::ECDynArray<MapTravelPoint*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> travelPathBeforeRandomEncounter;
    Attribute<ECBase::ECDynArray<MapTravelPoint*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> travelPathAfterRandomEncounter;
    char pad134[0x38];
    Attribute<MapLocation*, PointerMemberLookup, InternalStorage, ObserverNotification> playerLocation;
    virtual void SaveToStruct(void* writer);
};

// FUNCTION: 0x007C61B0
void MapObject::SaveToStruct(void* writer)
{
    Gff4::BlockRef* block = static_cast<Gff4::BlockRef*>(writer);
    if (!block->a) return;
    CGameObject::SaveToStruct(writer);
    Gff4::BlockRef list1 = block->GetStructListField(0x4192);
    if (list1.a) {
        ECBase::ECDynArray<MapLocation*>& array = locations.Get();
        unsigned count = array.size();
        list1.ResizeList(count);
        for (unsigned i = 0; i < count; ++i) {
            Gff4::BlockRef element = list1.GetStructListElement(i);
            array.At(i)->SaveToStruct(&element);
        }
    }
    Gff4::BlockRef list2 = block->GetStructListField(0x419c);
    if (list2.a) {
        ECBase::ECDynArray<MapTravelPoint*>& array = travelPathBeforeRandomEncounter.Get();
        unsigned count = array.size();
        list2.ResizeList(count);
        for (unsigned i = 0; i < count; ++i) {
            Gff4::BlockRef element = list2.GetStructListElement(i);
            array.At(i)->WriteToSave(&element);
        }
    }
    Gff4::BlockRef list3 = block->GetStructListField(0x419d);
    if (list3.a) {
        ECBase::ECDynArray<MapTravelPoint*>& array = travelPathAfterRandomEncounter.Get();
        unsigned count = array.size();
        list3.ResizeList(count);
        for (unsigned i = 0; i < count; ++i) {
            Gff4::BlockRef element = list3.GetStructListElement(i);
            array.At(i)->WriteToSave(&element);
        }
    }
    block->SetStringById(0x4190, &tag.Get());
    MapLocation* location = playerLocation.Get();
    if (location) block->SetStringById(0x4191, &location->areaTag.Get());
}
