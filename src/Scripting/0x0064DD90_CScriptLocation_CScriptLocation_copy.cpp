struct Vec3 {
    float x, y, z;
};

class CScriptLocation {
public:
    Vec3 position;
    int unk0C;
    Vec3 orientation;
    int unk1C;
    int area;
    CScriptLocation& operator=(const CScriptLocation& src);
};

// FUNCTION: 0x0064DD90
CScriptLocation& CScriptLocation::operator=(const CScriptLocation& src)
{
    position.x = src.position.x;
    position.y = src.position.y;
    position.z = src.position.z;
    orientation.x = src.orientation.x;
    orientation.y = src.orientation.y;
    orientation.z = src.orientation.z;
    area = src.area;
    return *this;
}
