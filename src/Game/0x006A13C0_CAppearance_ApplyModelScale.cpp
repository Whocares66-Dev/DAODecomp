struct CRules {
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out);
};
extern CRules* g_rules;

class CAppearance {
public:
    char pad0[0x58];
    unsigned short appearanceType;  // +0x58
};

struct __declspec(align(16)) ScaleVec {
    float x, y, z;
};

__forceinline unsigned short AppearanceTypeOf(void* appearance)
{
    return ((CAppearance*)appearance)->appearanceType;
}

// FUNCTION: 0x006A13C0
bool __cdecl ApplyModelScale(void* appearance, void* model)
{
    ScaleVec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;

    if (g_rules->GetFloat(2, AppearanceTypeOf(appearance), 0xa3977767, &v.x)) {
        if (g_rules->GetFloat(2, AppearanceTypeOf(appearance), 0xba8c4626, &v.y)) {
            if (g_rules->GetFloat(2, AppearanceTypeOf(appearance), 0x91a115e5, &v.z)) {
                typedef void (__thiscall *ScaleFn)(void*, float*);
                ScaleFn fn = (ScaleFn)(*(void***)model)[31];
                fn(model, &v.x);
                return true;
            }
        }
    }
    return false;
}
