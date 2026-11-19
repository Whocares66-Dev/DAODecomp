namespace Math {
class CollisionObject {
public:
    virtual ~CollisionObject();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C() = 0;
    virtual bool IntersectSegment(void* from, void* to, void* hit, void* params, void* p5);
    virtual void SetMatrixA(void* matrix);
    virtual void SetMatrixB(void* matrix);
};

class AABB : public CollisionObject {
public:
    int pad0[(0x110 - 4) / 4];
    float minX, minY, minZ;
    int unk11C;
    float maxX, maxY, maxZ;
    int unk12C;
    float centerX, centerY, centerZ;
    int unk13C;

    AABB();
    virtual void vf0C();
};
}

// FUNCTION: 0x00451C10
Math::AABB::AABB()
{
    minX = 0.0f;
    minY = 0.0f;
    minZ = 0.0f;
    maxX = 0.0f;
    maxY = 0.0f;
    maxZ = 0.0f;
    centerX = 0.0f;
    centerY = 0.0f;
    centerZ = 0.0f;
}
