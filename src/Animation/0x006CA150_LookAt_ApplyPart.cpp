// Candidate for 0x006CA150 LookAt::ApplyPart.
#include <math.h>

#include "Quaternion.h"
#include "Math/VectorUA4f.h"

struct PartLookAtController {
    char pad0[0x24];
    Quaternion rotation;
    void Update(float dt, Quaternion q, bool forceApply);
};

struct LookAt {
    static void __stdcall ApplyPart(PartLookAtController* p, unsigned char flag, float dt, float* q, bool force);
};

// FUNCTION: 0x006CA150
void __stdcall LookAt::ApplyPart(PartLookAtController* p, unsigned char flag, float dt, float* q, bool force)
{
    struct RotationTemp : Quaternion { ~RotationTemp() {} };
    if (flag != 0) {
        p->Update(dt, *(Quaternion*)q, force);
        RotationTemp c;
        Quaternion product;
        *(Quaternion*)q = *Quaternion::Multiply(&product, *(Quaternion*)q, *p->rotation.Conjugate(&c));
    } else {
        float a = p->rotation.w;
        if (!((float)fabs(a) < 0.9999)) {
            return;
        }
        p->Update(dt, *(const Quaternion*)Math::VectorUA4f::UnitW(), force);
        RotationTemp c;
        Quaternion product;
        *(Quaternion*)q = *Quaternion::Multiply(&product, *(Quaternion*)q, *p->rotation.Conjugate(&c));
    }
}
