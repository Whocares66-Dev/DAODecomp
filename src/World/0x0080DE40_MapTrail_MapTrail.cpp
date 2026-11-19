// Candidate for 0x0080DE40 MapTrail::MapTrail.

namespace std {
struct wstring {
    int raw[7];   // 0x1C bytes
    wstring();
    ~wstring();
};
template<class T>
struct vector {
    int raw[4];   // 0x10 bytes
    vector(unsigned int count);
    ~vector();
};
}

struct MapTrailPoint;

class MapTrail {
public:
    MapTrail();
    virtual ~MapTrail();
    std::wstring primaryPinTag;   // +0x04
    std::wstring secondPinTag;    // +0x20
    std::vector<MapTrailPoint> points; // +0x3C
};

// FUNCTION: 0x0080DE40
MapTrail::MapTrail()
    : primaryPinTag(), secondPinTag(), points(0)
{
}
