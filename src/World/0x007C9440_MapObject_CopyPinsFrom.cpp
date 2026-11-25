#include "MapObject.h"

template <class T>
class VectorAtOrEmpty {
public:
    static T s_empty;
};

class MapLocation {
public:
    char pad0[0x70];
    unsigned int field70;
};

extern "C" void __cdecl _invalid_parameter_noinfo();

__forceinline unsigned int* GetOrDefault(ECBase::ECDynArray<unsigned int>* a, unsigned int index)
{
    if (a->RawFirst() != 0) {
        if (index < (a->RawFirst() == 0 ? 0u : (unsigned int)(a->RawLast() - a->RawFirst()))) {
            if (!(index < (a->RawFirst() == 0 ? 0u : (unsigned int)(a->RawLast() - a->RawFirst())))) _invalid_parameter_noinfo();
            return a->RawFirst() + index;
        }
    }
    return (unsigned int*)&ECBase::ECDynArray<MapLocation*>::s_default;
}

__forceinline MapTrail* TrailOrEmpty(ECBase::ECDynArray<MapTrail>* a, unsigned int index)
{
    if (a->RawFirst() != 0) {
        if (index < (a->RawFirst() == 0 ? 0u : (unsigned int)(a->RawLast() - a->RawFirst()))) {
            if (!(index < (a->RawFirst() == 0 ? 0u : (unsigned int)(a->RawLast() - a->RawFirst())))) _invalid_parameter_noinfo();
            return a->RawFirst() + index;
        }
    }
    return &VectorAtOrEmpty<MapTrail>::s_empty;
}

// FUNCTION: 0x007C9440
void MapObject::CopyPinsFrom(MapObject* other)
{
    if (other != 0) {
        ECBase::ECDynArray<unsigned int>* ids = (ECBase::ECDynArray<unsigned int>*)other->locations.GetValueAddress();
        ECBase::ECDynArray<MapLocation*>* dst = this->locations.GetValueAddress();
        for (unsigned int i = 0; i < ids->size(); i++) {
            unsigned int* p = GetOrDefault(ids, i);
            unsigned int value = *p;
            unsigned int key = value;
            ((MapLocation*)value)->field70 = this->CGameObject_data.Get();
            dst->push_back(*(MapLocation**)&key);
        }
        ids->Clear(false);
        other->locations.NotifyObservers();
        this->locations.NotifyObservers();

        ECBase::ECDynArray<MapTrail>* srcT = &other->trails;
        ECBase::ECDynArray<MapTrail>* dstT = &this->trails;
        for (unsigned int n = 0; n < srcT->size(); n++) {
            MapTrail* v = TrailOrEmpty(srcT, n);
            dstT->push_back(*v);
        }
        srcT->Clear(false);
    }
}
