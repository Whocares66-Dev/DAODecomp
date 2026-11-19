// Candidate for 0x007C7070 MapTrail::operator=.

namespace std {
struct wstring {
    int raw[7];   // 0x1C bytes
    wstring& operator=(const wstring& other);
};
template<class T>
struct vector {
    int raw[4];   // 0x10 bytes
    vector& operator=(const vector& other);
};
}

struct MapTrailPoint;

class MapTrail {
public:
    int unk0;
    std::wstring primaryPinTag;   // +0x04
    std::wstring secondPinTag;    // +0x20
    std::vector<MapTrailPoint> points; // +0x3C
    void* operator=(void* other);
};

// FUNCTION: 0x007C7070
void* MapTrail::operator=(void* other)
{
    MapTrail* o = (MapTrail*)other;
    primaryPinTag = o->primaryPinTag;
    secondPinTag = o->secondPinTag;
    points = o->points;
    return this;
}
