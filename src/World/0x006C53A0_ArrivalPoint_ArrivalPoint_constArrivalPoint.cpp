namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

class ResRef {
public:
    unsigned char bytes[0x41];
};

namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

class ArrivalPoint {
public:
    ResRef areaResRef;
    std::wstring areaTag;
    std::wstring waypointTag;
    int flags7C;
    Math::Vector4f position;
    Math::Vector4f facing;
    ArrivalPoint(const ArrivalPoint& src);
    ~ArrivalPoint();
};

// FUNCTION: 0x006C53A0
ArrivalPoint::ArrivalPoint(const ArrivalPoint& src)
    : areaResRef(src.areaResRef), areaTag(src.areaTag), waypointTag(src.waypointTag) {
    flags7C = src.flags7C;
    position.x = src.position.x;
    position.y = src.position.y;
    position.z = src.position.z;
    facing.x = src.facing.x;
    facing.y = src.facing.y;
    facing.z = src.facing.z;
}
