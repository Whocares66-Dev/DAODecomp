// Candidate for 0x007CDD30 EC::Cutscene::Actor::GetPosition.
#include <xmmintrin.h>

class Vector3 {
public:
    void* FromHomogeneous(void* v);
    float x, y, z, w;
};

class AnimBase {
public:
    void* GetPosition(void* outPosition);
    void* GetPosition();
};

class CClientExoApp {
public:
    void* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetMappedCreature();
    void* GetPosition(void* outPosition);

    char pad0[0x154];
    void* model;
    char pad1[0x1C0 - 0x158];
    unsigned int mappedCreatureId;
    char pad2[0x1E0 - 0x1C4];
    AnimBase* assembledEntity;
};
}
}

// FUNCTION: 0x007CDD30
void* EC::Cutscene::Actor::GetPosition(void* outPosition)
{
    float* out = (float*)outPosition;
    __declspec(align(16)) float local[4];
    Vector3 v;
    if (mappedCreatureId != 0xffffffff) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        if (g_clientExoApp != 0) {
            void* creature = GetMappedCreature();
            if (creature != 0) {
                
                float* r = (float*)((AnimBase* (__thiscall*)(void*))(*(void***)((char*)creature + 0x70))[0x60 / 4])((char*)creature + 0x70)->GetPosition(local);
                _mm_store_ps((float*)outPosition, _mm_load_ps(r));
                return outPosition;
            }
        }
        return outPosition;
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    if (model != 0) {
        void* p = ((void* (__thiscall*)(void*, void*))(*(void***)model)[0x34 / 4])(model, local);
        float* r = (float*)v.FromHomogeneous(p);
        _mm_store_ps((float*)outPosition, _mm_load_ps(r));
        return outPosition;
    }
    if (assembledEntity != 0) {
        float* r = (float*)assembledEntity->GetPosition(&v);
        _mm_store_ps((float*)outPosition, _mm_load_ps(r));
    }
    return outPosition;
}



