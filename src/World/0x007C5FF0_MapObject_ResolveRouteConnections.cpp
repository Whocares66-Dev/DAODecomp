// Candidate for 0x007C5FF0 MapObject::ResolveRouteConnections.

#include "MapTrailPoint.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase { class ECString { public: int data[7]; }; }



class MapTrail {
public:
    int pad0;
    ECBase::ECString firstPinTag;
    ECBase::ECString secondPinTag;
    int pad3C;
    struct {
        MapTrailPoint* first;
        MapTrailPoint* last;
    } points;
    int padEnd;
};

namespace std {
template <class T>
struct vector {
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
};
}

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
    std::vector<MapTrail> trails;

    template <class T> T* VectorAtOrEmpty(std::vector<T>& v, unsigned int index)
    {
        if (index < v.size()) {
            return &v[index];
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
    for (unsigned int i = 0; i < trails.size(); ++i) {
        MapTrail* t = VectorAtOrEmpty(trails, i);
        volatile unsigned int from;
        unsigned int to;
        bool ok = true;
        ok &= FindPinIndexByTag(t->firstPinTag, const_cast<unsigned*>(&from));
        ok &= FindPinIndexByTag(t->secondPinTag, &to);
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
