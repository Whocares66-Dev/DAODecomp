class CCObject {
public:
    void SetPosition(void* position, bool force);
};

class CCCreature : public CCObject {
public:
    int pad0[0x120 / 4];
    float posX;   // 0x120
    float posY;   // 0x124
    float posZ;   // 0x128
    void CreatePhysicsController(float unusedA, float unusedB);
    void SnapToGround(float* position);
    void RebuildPhysicsAtPosition();
};

extern float DAT_00AE2E00;

__declspec(align(16)) struct Vec3f {
    float x;
    float y;
    float z;
};

// FUNCTION: 0x006B7530
void CCCreature::RebuildPhysicsAtPosition()
{
    CreatePhysicsController(DAT_00AE2E00, DAT_00AE2E00);
    Vec3f p;
    p.x = posX;
    p.y = posY;
    p.z = posZ;
    SnapToGround(&p.x);
    CCObject::SetPosition(&p, false);
}
