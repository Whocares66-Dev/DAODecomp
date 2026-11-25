// Candidate for 0x0079F540 CGameObject::GetVisualParams. Check: python tools/daocheck.py <this file>

#include "VisualEffectParams.h"
#include "Math/VectorUA4f.h"


#include "CGameEffect.h"
#include "CGameObject.h"

// FUNCTION: 0x0079F540
void CGameObject::GetVisualParams(CGameEffect* self, VisualEffectParams* param_2, int* param_3)
{
    CDataArrays* a = &self->engineParams;
    if (a->GetInteger(4) != 0) {
        float local[4];
        float w = 1.0f;
        void* t = ((Math::VectorUA4f*)local)->SetFromVector3W((const float*)a->GetVector(3), w);
        param_2->SetTint(t);
    }
    float s = a->GetFloat(3);
    param_2->scale = s;
    if (s < 0.000001f) {
        param_2->scale = 1.0f;
    }
    param_2->f0 = a->GetInteger(2);
    *param_3 = a->GetInteger(5);
}
