namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

class ResRef {
public:
    int pad[0x41 / 4 + 1];
    ResRef();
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
    ArrivalPoint();
    ~ArrivalPoint();
};

// FUNCTION: 0x005FE0C0
ArrivalPoint::ArrivalPoint() {
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    facing.x = 0.0f;
    facing.y = 0.0f;
    facing.z = 0.0f;
}
