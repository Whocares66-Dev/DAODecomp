namespace Math {
struct Vector3 {
    float x, y, z;
    Vector3() {}
    void Set(float _x, float _y, float _z) { x = _x; y = _y; z = _z; }
};

class CollisionOutputParameter {
public:
    int unk4;
    Vector3 unk8;
    Vector3 unk14;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    float unk30;
    int unk34;
    int unk38;
    int unk3C;
    CollisionOutputParameter()
    {
        unk3C = 0;
        unk8.Set(0.0f, 0.0f, 0.0f);
        unk14.Set(0.0f, 0.0f, 1.0f);
        unk20 = 0;
        unk24 = 0;
        unk28 = -1;
        unk2C = 0;
        unk30 = 0.0f;
        unk4 = 0;
        unk34 = -1;
        unk38 = -1;
    }
    virtual ~CollisionOutputParameter();
    virtual void Reset();
};
}

class CWalkHitInfo : public Math::CollisionOutputParameter {
public:
    int unk40;
    int unk44;
    CWalkHitInfo();
};

// FUNCTION: 0x006A43F0
CWalkHitInfo::CWalkHitInfo()
{
    unk40 = 0;
    unk44 = 0;
}
