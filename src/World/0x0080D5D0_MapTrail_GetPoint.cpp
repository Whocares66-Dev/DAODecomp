struct MapTrailPoint {
    int unk0;
    float x;
    float y;
};

namespace ECBase {
template<class T>
struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    int unk1;
    T* operator[](unsigned int index);
    int size() const { return first == 0 ? 0 : (int)(last - first); }
};
}

class MapTrail {
public:
    int pad0[0xF];                                 // +0x00
    ECBase::ECDynArray<MapTrailPoint> points;      // +0x3C
    bool GetPoint(unsigned int index, void* outPoint);
};

// FUNCTION: 0x0080D5D0
bool MapTrail::GetPoint(unsigned int index, void* outPoint)
{
    bool ok = false;
    if (outPoint != 0) {
        ECBase::ECDynArray<MapTrailPoint>* arr = &points;
        if (index < (unsigned int)arr->size()) {
            MapTrailPoint* p = (*arr)[index];
            MapTrailPoint* out = (MapTrailPoint*)outPoint;
            out->x = p->x;
            out->y = p->y;
            ok = true;
        }
    }
    return ok;
}
