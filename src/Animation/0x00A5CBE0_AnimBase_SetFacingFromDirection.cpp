#include "Quaternion.h"  // verified class header (tools/adopt.py)

// Bind the angle helpers to the static methods defined in src/Core.
extern "C" float __cdecl FUN_004EE570(const Vector3& direction);
extern "C" float __cdecl FUN_004EE5A0(const Vector3* direction);
#pragma comment(linker, "/alternatename:_FUN_004EE570=?ToAngle@Vector3@@SAMABV1@@Z")
#pragma comment(linker, "/alternatename:_FUN_004EE5A0=?Elevation@Vector3@@SAMPBV1@@Z")

// Roll takes its four floats by value with a memberwise copy.
struct RollArgument : Quaternion {
    RollArgument(const Quaternion& source) { Quaternion::operator=(source); }
    ~RollArgument() {}
};

class AnimModelLods {
public:
    int unk0;
    void* currentModel;
};

// object at currentModel-4
class LodPart {
public:
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void GetOrientation(Quaternion* out);
};

// object at currentModel
class ModelObj {
public:
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void SetRotation(Quaternion* q);
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    bool SetFacingFromDirection(Vector3* direction, bool useElevation);
};

// FUNCTION: 0x00A5CBE0
bool AnimBase::SetFacingFromDirection(Vector3* direction, bool useElevation)
{
    char* cur = (char*)modelLods->currentModel;
    if (cur != 0) {
        char* base = cur - 8;
        if (base != 0) {
            LodPart* part = (LodPart*)(base + 4);
            Quaternion q;
            part->GetOrientation(&q);
            float yaw = FUN_004EE570(*direction);
            float pitch = useElevation ? FUN_004EE5A0(direction) : Quaternion::Pitch(&q);
            float roll = reinterpret_cast<float (__cdecl *)(RollArgument)>(&Quaternion::Roll)(q);
            Quaternion out;
            ModelObj* m = (ModelObj*)(base + 8);
            m->SetRotation(Quaternion::FromYawPitchRoll(&out, yaw, pitch, roll));
            return true;
        }
    }
    return false;
}
