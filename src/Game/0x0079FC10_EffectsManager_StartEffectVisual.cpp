// Candidate for 0x0079FC10 EffectsManager::StartEffectVisual.
#include "VisualEffectParams.h"

// The shared header has partial declarations of CGameEffect and Stub.
// Supplement their member declarations without changing either layout.
#define GetAnimationPriority() GetAnimationPriority(); void GetVisualParams(void* effect, VisualEffectParams* params, int* out)
#define GetDword_0x0() GetDword_0x0(); void FreeBuffer_0xC()
#include "EffectsHolder.h"
#undef GetDword_0x0
#undef GetAnimationPriority

class CDataArrays {
public:
    int GetInteger(unsigned int index);
    void SetInteger(unsigned int index, int value);
};

struct ScopedVisualEffectParams : VisualEffectParams {
    ScopedVisualEffectParams() { scale = 1.0f; f0 = 0; owner = -1; tint = 0; }
    ~ScopedVisualEffectParams() { reinterpret_cast<Stub*>(this)->FreeBuffer_0xC(); }
};

// Layout view for effect fields not exposed by EffectsHolder.h.
struct EffectVisualState {
    int pad0[0x48 / 4];
    int f48;
    int pad1[2];
    CDataArrays data54;
    int pad2[(0x74 - 0x58) / 4];
    int f74;
};

class EffectHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual int vf40(VisualEffectParams* p, int handle, int v, int flag, int zero);
};

class EffectsManager {
public:
    void StartEffectVisual(void* holder, void* effect, int flag);
    void SelectTopEffectVisual(void* holder, void* effect, bool flag);
};

// FUNCTION: 0x0079FC10
void EffectsManager::StartEffectVisual(void* holder, void* effect, int flag)
{
    EffectVisualState* e = (EffectVisualState*)effect;
    if (e->data54.GetInteger(2) > 0 && e->f48 == 0) {
        if (EffectsHolder::ShouldStartEffectVisual(e, holder)) {
            ScopedVisualEffectParams lp;
            static_cast<CGameEffect*>(holder)->GetVisualParams(e, &lp, (int*)&effect);
            int out = (int)effect;
            int h = e->f74;
            int handle = ((EffectHolder*)holder)->vf40(&lp, h, out, flag, 0);
            e->f74 = handle;
            SelectTopEffectVisual(holder, e, true);
            return;
        }
    }
    e->data54.SetInteger(2, 0);
}
