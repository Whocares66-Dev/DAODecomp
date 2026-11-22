// Candidate for 0x007C9440 MapObject::CopyPinsFrom.

#include "MapTrail.h"  // verified class header (tools/adopt.py)
class MapLocation;

namespace ECBase {
template <> struct ECDynArray<unsigned int> {
    int unk0; unsigned int* first; unsigned int* last; int unk1;
    void Clear(bool freeStorage);
};
template <> struct ECDynArray<MapLocation*> {
    int unk0; MapLocation** first; MapLocation** last; int unk1;
    static unsigned int s_default;
};
}
namespace std {
template <> struct vector<unsigned int> : ECBase::ECDynArray<unsigned int> {
    unsigned int size();
};
template <> struct vector<MapTrail> : ECBase::ECDynArray<MapTrail> {
    unsigned int size();
    void push_back(const MapTrail& value);
    void clear(bool release);
};
}

template <class T>
class VectorAtOrEmpty {
public:
    static T s_empty;
};

class Stub {
public:
    void* GetAddress_0xC();
};

class LocationsAttr {
public:
    void* GetAddress_0xC();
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
};

class AttrU {
public:
    unsigned int Get();
};

class MapLocation {
public:
    char pad0[0x70];
    unsigned int field70;
};

class MapObject {
public:
    char pad0[4];
    AttrU field_0x4;
    char pad1[0x70 - 4 - sizeof(AttrU)];
    unsigned int field70;
    char pad2[0xD0 - 0x74];
    LocationsAttr locations;
    char pad3[0xEC - 0xD0 - sizeof(LocationsAttr)];
    std::vector<MapTrail> trails;

    void CopyPinsFrom(MapObject* other);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

__forceinline unsigned int* GetOrDefault(std::vector<unsigned int>* a, unsigned int index)
{
    if (a->first != 0) {
        if (index < (a->first == 0 ? 0u : (unsigned int)(a->last - a->first))) {
            if (!(index < (a->first == 0 ? 0u : (unsigned int)(a->last - a->first)))) _invalid_parameter_noinfo();
            return a->first + index;
        }
    }
    return &ECBase::ECDynArray<MapLocation*>::s_default;
}

__forceinline MapTrail* TrailOrEmpty(std::vector<MapTrail>* a, unsigned int index)
{
    if (a->first != 0) {
        if (index < (a->first == 0 ? 0u : (unsigned int)(a->last - a->first))) {
            if (!(index < (a->first == 0 ? 0u : (unsigned int)(a->last - a->first)))) _invalid_parameter_noinfo();
            return a->first + index;
        }
    }
    return &VectorAtOrEmpty<MapTrail>::s_empty;
}

// FUNCTION: 0x007C9440
void MapObject::CopyPinsFrom(MapObject* other)
{
    if (other != 0) {
        std::vector<unsigned int>* ids = (std::vector<unsigned int>*)other->locations.GetAddress_0xC();
        std::vector<void*>* dst = (std::vector<void*>*)this->locations.GetAddress_0xC();
        for (unsigned int i = 0; i < ids->size(); i++) {
            unsigned int* p = GetOrDefault(ids, i);
            unsigned int value = *p;
            unsigned int key = value;
            ((MapLocation*)value)->field70 = this->field_0x4.Get();
            dst->push_back(*(void**)&key);
        }
        ids->Clear(false);
        other->locations.vf24();
        this->locations.vf24();

        std::vector<MapTrail>* srcT = &other->trails;
        std::vector<MapTrail>* dstT = &this->trails;
        for (unsigned int n = 0; n < srcT->size(); n++) {
            MapTrail* v = TrailOrEmpty(srcT, n);
            dstT->push_back(*v);
        }
        srcT->clear(false);
    }
}
