// Candidate for 0x007C76C0 MapObject::GetTrail.

#include "MapTrail.h" // verified class header (tools/adopt.py)

struct MapTrailVec
{
    int unk0;
    MapTrail *first;
    MapTrail *last;
};

class MapObject
{
  public:
    char pad0[0xEC];
    MapTrailVec trails;
    template <class T> void *VectorAtOrEmpty(unsigned int index);
    bool GetTrail(unsigned int index, void *outTrail);
};

// FUNCTION: 0x007C76C0
bool MapObject::GetTrail(unsigned int index, void *outTrail)
{
    bool result = false;
    if (outTrail != 0)
    {
        MapTrailVec *v = &trails;
        if (v->first != 0)
        {
            int count = (int)(v->last - v->first);
            unsigned int n = (volatile unsigned int &)index;
            if (n < (unsigned int)count)
            {
                void *other = ((MapObject *)v)->VectorAtOrEmpty<MapTrail>(n);
                ((MapTrail *)outTrail)->operator=(other);
                result = true;
            }
        }
    }
    return result;
}
