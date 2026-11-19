// Candidate for 0x0079F540 CGameEffect::GetVisualParams. Check: python tools/daocheck.py <this file>

class CDataArrays {
public:
    int GetInteger(unsigned int index);
    float GetFloat(unsigned int index);
    void* GetVector(unsigned int index);
};

class Vector4f {
public:
    float x, y, z, w;
    void* SetFromVector3W(void* xyz, float w);
};

class VisualEffectParams {
public:
    int row;
    int pad4;
    float scale;
    void SetTint(void* rgba);
};

class CGameEffect {
public:
    char pad0[0x54];
    CDataArrays arrays;
    static void __stdcall GetVisualParams(CGameEffect* self, VisualEffectParams* param_2, int* param_3);
};

// FUNCTION: 0x0079F540
void __stdcall CGameEffect::GetVisualParams(CGameEffect* self, VisualEffectParams* param_2, int* param_3)
{
    CDataArrays* a = &self->arrays;
    if (a->GetInteger(4) != 0) {
        Vector4f local;
        float w = 1.0f;
        void* t = local.SetFromVector3W(a->GetVector(3), w);
        param_2->SetTint(t);
    }
    float s = a->GetFloat(3);
    param_2->scale = s;
    if (s < 0.000001f) {
        param_2->scale = 1.0f;
    }
    param_2->row = a->GetInteger(2);
    *param_3 = a->GetInteger(5);
}
