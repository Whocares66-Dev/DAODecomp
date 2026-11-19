namespace Math {
class AABB {
public:
    char pad0[0x110];
    float minX, minY, minZ;
    int unk11C;
    float maxX, maxY, maxZ;
    int unk12C;
    float centerX, centerY, centerZ;
    int unk13C;

    void UpdateCenter();
};
}

// FUNCTION: 0x004D2B40
void Math::AABB::UpdateCenter()
{
    centerX = (maxX + minX) * 0.5;
    centerY = (maxY + minY) * 0.5;
    centerZ = (maxZ + minZ) * 0.5;
}
