// Candidate for 0x00695FE0 CCObject::ApplyCameraShake.

class CDataArrays {
public:
    float GetFloat(int index);
};

class VfxManager {
public:
    static VfxManager* Get();
    void StartCameraShake(int durationMs, float a, float b, float c, float d);
};

class CCObject {
public:
    int pad0[0x94];
    unsigned char unk250;
    unsigned char unk251;
    unsigned char unk252;
    unsigned char unk253;
    unsigned char unk254;
    unsigned char active;
    int pad1[0x56];
    unsigned char unk3AE;
    unsigned char unk3AF;
    unsigned char unk3B0;
    unsigned char deactivationPending;
    int IsActive();
    void SetOrientation(float* v);
    void SetFacingAngle(float angle);
    void ApplyCameraShake(void* effect);
};

// FUNCTION: 0x00695FE0
void CCObject::ApplyCameraShake(void* effect)
{
    CDataArrays* e = (CDataArrays*)effect;
    int durationMs = *(int*)((char*)effect + 0x2c);
    float a = e->GetFloat(0);
    float b = e->GetFloat(1);
    float c = e->GetFloat(2);
    float d = e->GetFloat(3);
    VfxManager::Get()->StartCameraShake(durationMs, a, b, c, d);
}
