#include "../../include/VisualEffectCache/VisualEffectEntry.h"

class C2DASource {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool GetStringByRowId(unsigned int row, unsigned int col, std::wstring* out);
    virtual bool GetFloatByRowId(unsigned int row, unsigned int col, float* out);
    virtual bool GetIntByRowId(unsigned int row, unsigned int col, int* out);
    virtual bool GetBoolByRowId(unsigned int row, unsigned int col, unsigned char* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    int unk0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

extern std::wstring g_emptyWString;

namespace ECBase {
template<class T> struct ECStaticArray { static float s_default; };
}

// From src/Rendering/0x007E9E00_VisualEffectCache_VisualEffectEntry_Load.cpp
// FUNCTION: 0x007E9E00
void VisualEffectCache::VisualEffectEntry::Load()
{
    C2DASource* t = g_rules->gdaStore->FindTable(8);
    if (t != 0) {
        int a = 0, b = 0, c = 0;
        t->GetIntByRowId(key, 0xbb94f826, &a);
        t->GetIntByRowId(key, 0xb7c35e1b, &b);
        t->GetIntByRowId(key, 0xadbb18bd, &c);
        unk0C = (a > 0 || b > 0 || c > 0) ? 1 : 0;
        t->GetBoolByRowId(key, 0x5c35c9c5, &pauseAnimate);
        t->GetBoolByRowId(key, 0xbe06f2ef, &crustEffect);
        t->GetBoolByRowId(key, 0x9e459c07, &fixedOrientation);
        t->GetStringByRowId(key, 0x1109e419, &blendTreeName);
        t->GetStringByRowId(key, 0xf2692253, &tint);
        unsigned int k = key;
        if (t->GetStringByRowId(k, 0x14169941, &impactSound) && impactSound.pad[5] != 0) {
            t->GetFloatByRowId(key, 0x4f23f2a0, &impactSoundVolume);
            t->GetFloatByRowId(key, 0xf068b861, &impactSoundPitch);
        }
        unsigned int k2 = key;
        if (t->GetStringByRowId(k2, 0x17fb7406, &durationSound) && durationSound.pad[5] != 0) {
            t->GetFloatByRowId(key, 0x1ce8f87b, &durationSoundVolume);
            t->GetFloatByRowId(key, 0x6e4ae829, &durationSoundPitch);
        }
        unsigned int k3 = key;
        if (t->GetStringByRowId(k3, 0x896c1d4f, &cessationSound) && cessationSound.pad[5] != 0) {
            t->GetFloatByRowId(key, 0xbb9bd79b, &cessationSoundVolume);
            t->GetFloatByRowId(key, 0x66974335, &cessationSoundPitch);
        }
        WStringArray* m = &modelNames;
        m->Resize(3);
        FixedArray<float>* s = &sizes;
        s->Resize(3);
        std::wstring* w = &g_emptyWString;
        if (m->count > 0) w = m->items;
        t->GetStringByRowId(key, 0xe2c28829, w);
        float* f = &ECBase::ECStaticArray<float>::s_default;
        if (s->count > 0) f = s->data;
        t->GetFloatByRowId(key, 0x514cc359, f);
        f = &ECBase::ECStaticArray<float>::s_default;
        if (s->count > 0) f = s->data;
        if (*f > 0.0f) {
            if (m->count <= 1) w = &g_emptyWString; else w = m->items + 1;
            t->GetStringByRowId(key, 0xc9efdbea, w);
            if (s->count <= 1) f = &ECBase::ECStaticArray<float>::s_default; else f = s->data + 1;
            t->GetFloatByRowId(key, 0x7a61909a, f);
            if (m->count <= 2) w = &g_emptyWString; else w = m->items + 2;
            t->GetStringByRowId(key, 0xd0f4eaab, w);
            if (s->count <= 2) f = &ECBase::ECStaticArray<float>::s_default; else f = s->data + 2;
            t->GetFloatByRowId(key, 0x637aa1db, f);
        }
    }
}

// From src/Rendering/0x007EAD30_VisualEffectCache_VisualEffectEntry_VisualEffectEntry.cpp
// FUNCTION: 0x007EAD30
VisualEffectCache::VisualEffectEntry::VisualEffectEntry()
{
    durationSoundVolume = 0.0f;
    unk0C = 0;
    durationSoundPitch = 0.0f;
    pauseAnimate = 0;
    impactSoundVolume = 0.0f;
    crustEffect = 0;
    impactSoundPitch = 0.0f;
    fixedOrientation = 0;
    cessationSoundVolume = 0.0f;
    cessationSoundPitch = 0.0f;
}
