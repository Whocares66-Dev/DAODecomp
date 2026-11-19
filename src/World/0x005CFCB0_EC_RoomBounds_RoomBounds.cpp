// Candidate for 0x005CFCB0 EC::RoomBounds::RoomBounds.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace EC {
class RoomBounds {
public:
    RoomBounds(const float* min, const float* max, const wchar_t* n);
    float minX;
    float minY;
    float minZ;
    float maxX;
    float maxY;
    float maxZ;
    std::wstring name;
};
}

// FUNCTION: 0x005CFCB0
EC::RoomBounds::RoomBounds(const float* min, const float* max, const wchar_t* n)
    : minX(min[0]), minY(min[1]), minZ(min[2]), maxX(max[0]), maxY(max[1]), maxZ(max[2]), name(n)
{
}
