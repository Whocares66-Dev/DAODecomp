// Candidate for 0x0080DD50 MapTrail::MapTrail(const MapTrail&).

namespace std {
struct wstring {
    int raw[7];   // 0x1C bytes
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
template<class T>
struct vector {
    int raw[4];   // 0x10 bytes
    vector();
    vector(const vector& other);
    ~vector();
};
}

struct MapTrailPoint;

class MapTrail {
public:
    MapTrail();
    MapTrail(const MapTrail& other);
    virtual ~MapTrail();
    std::wstring primaryPinTag;   // +0x04
    std::wstring secondPinTag;    // +0x20
    std::vector<MapTrailPoint> points; // +0x3C
};

// FUNCTION: 0x0080DD50
MapTrail::MapTrail(const MapTrail& other)
    : primaryPinTag(other.primaryPinTag),
      secondPinTag(other.secondPinTag),
      points(other.points)
{
}
