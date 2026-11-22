// Candidate for 0x007C5FF0 MapObject::ResolveRouteConnections.

#include "ECBase/ECString.h"
// MapTrail's verified header carries legacy STL layout declarations. Keep
// those in a separate namespace from the library used by ECString.
#define std MapTrailTypes
#include "MapTrail.h"
#undef std

extern "C" void __cdecl _invalid_parameter_noinfo();

template <class T> class VectorAtOrEmpty {
public:
    static T s_empty;
};

class MapLocation {
public:
    void AddConnection(int a, int b, int c);
};

class MapObject {
public:
    char pad0[0xEC];
    MapTrailTypes::vector<MapTrail> trails;

    template <class T> T* VectorAtOrEmpty(MapTrailTypes::vector<T>& v, unsigned int index)
    {
        if (index < (unsigned)v.size()) {
            if (!(index < (unsigned)v.size())) _invalid_parameter_noinfo();
            return v.first + index;
        }
        return &::VectorAtOrEmpty<T>::s_empty;
    }

    MapLocation* PinAt(unsigned int index);
    bool FindPinIndexByTag(const ECBase::ECString& tag, unsigned int* outIndex);
    void ResolveRouteConnections();
};

// FUNCTION: 0x007C5FF0
void MapObject::ResolveRouteConnections()
{
    for (unsigned int i = 0; i < (unsigned)trails.size(); ++i) {
        MapTrail* t = VectorAtOrEmpty(trails, i);
        volatile unsigned int from;
        unsigned int to;
        bool ok = true;
        ok &= FindPinIndexByTag(reinterpret_cast<const ECBase::ECString&>(t->primaryPinTag), const_cast<unsigned*>(&from));
        ok &= FindPinIndexByTag(reinterpret_cast<const ECBase::ECString&>(t->secondPinTag), &to);
        if (ok) {
            unsigned f = from;
            MapLocation* locs[2];
            locs[0] = PinAt(f);
            locs[1] = PinAt(to);
            int n = t->points.first == 0 ? 0 : (int)(t->points.last - t->points.first);
            locs[0]->AddConnection(to, i, n);
            locs[1]->AddConnection(f, i, n);
        }
    }
}
