struct Vec3 {
    float x, y, z;
    Vec3() : x(0), y(0), z(0) {}
};

class CScriptLocation {
public:
    Vec3 position;
    int unk0C;
    Vec3 orientation;
    int unk1C;
    int area;
    CScriptLocation();
};

// FUNCTION: 0x007ABD00
CScriptLocation::CScriptLocation()
{
    area = -1;
}
