#include "MapObject.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

template <class T> class VectorAtOrEmpty {
public:
    static T s_empty;
};

class MapLocation {
public:
    void AddConnection(int a, int b, int c);
};

template <class T> static __forceinline T* TrailAt(ECBase::ECDynArray<T>& v, unsigned int index)
{
    if (index < (unsigned)v.size()) {
        if (!(index < (unsigned)v.size())) _invalid_parameter_noinfo();
        return v.RawFirst() + index;
    }
    return &::VectorAtOrEmpty<T>::s_empty;
}

// FUNCTION: 0x007C5FF0
void MapObject::ResolveRouteConnections()
{
    for (unsigned int i = 0; i < (unsigned)trails.size(); ++i) {
        MapTrail* t = TrailAt(trails, i);
        volatile unsigned int from;
        unsigned int to;
        bool ok = true;
        ok &= FindPinIndexByTag(t->primaryPinTag, const_cast<unsigned*>(&from));
        ok &= FindPinIndexByTag(t->secondPinTag, &to);
        if (ok) {
            unsigned f = from;
            MapLocation* locs[2];
            locs[0] = PinAt(f);
            locs[1] = PinAt(to);
            int n = t->points.RawFirst() == 0 ? 0 : (int)(t->points.RawLast() - t->points.RawFirst());
            locs[0]->AddConnection(to, i, n);
            locs[1]->AddConnection(f, i, n);
        }
    }
}
