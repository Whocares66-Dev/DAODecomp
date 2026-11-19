namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
};
class Vector3f {
public:
    float x;
    float y;
    float z;
};
}

class CCObject {
public:
    int pad0[0x48];
    Math::Vector4f position;
    void GetStrikePoint(Math::Vector3f* __restrict out, int unused);
};

// FUNCTION: 0x0069A090
void CCObject::GetStrikePoint(Math::Vector3f* __restrict out, int unused)
{
    out->x = position.x;
    out->y = position.y;
    out->z = position.z;
}
