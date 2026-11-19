// Candidate for 0x0079FC10 EffectsManager::StartEffectVisual.

class Stub {
public:
    void FreeBuffer_0xC();
};

class CDataArrays {
public:
    int GetInteger(unsigned int index);
    void SetInteger(unsigned int index, int value);
};

struct VisualEffectParams : Stub {
    int f0;
    int f1;
    float f2;
    int f3;
    VisualEffectParams() { f2 = 1.0f; f0 = 0; f1 = -1; f3 = 0; }
    ~VisualEffectParams() { FreeBuffer_0xC(); }
};

class CGameEffect {
public:
    int pad0[0x48 / 4];
    int f48;
    int pad1[2];
    CDataArrays data54;
    int pad2[(0x74 - 0x58) / 4];
    int f74;
    void GetVisualParams(void* self, VisualEffectParams* p, int* q);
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

class EffectsHolder {
public:
    static unsigned char __cdecl ShouldStartEffectVisual(void* effect, void* target);
};

class EffectsManager {
public:
    void StartEffectVisual(void* holder, void* effect, int flag);
    void SelectTopEffectVisual(void* holder, void* effect, bool flag);
};

// FUNCTION: 0x0079FC10
void EffectsManager::StartEffectVisual(void* holder, void* effect, int flag)
{
    CGameEffect* e = (CGameEffect*)effect;
    if (e->data54.GetInteger(2) > 0 && e->f48 == 0) {
        if (EffectsHolder::ShouldStartEffectVisual(e, holder)) {
            VisualEffectParams lp;
            ((CGameEffect*)holder)->GetVisualParams(e, &lp, (int*)&effect);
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
