// Candidate for 0x004590B0 Renderer::AutoDetectVideoSettings.

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8();
    virtual unsigned int GetMaxTextureSize();
    static D3DGraphicsDriverManager* Get();
};
}

class OptionValue {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50();
    virtual void Set(int value);
};

class BoolOptionValue {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50();
    virtual void Set(bool value);
};

class CClientOptions {
public:
    char pad0[0x4a0];
    OptionValue v4a0;
    char pad1[0x4c0 - 0x4a0 - sizeof(OptionValue)];
    BoolOptionValue v4c0;
    char pad2[0x4d0 - 0x4c0 - sizeof(BoolOptionValue)];
    BoolOptionValue v4d0;
    char pad3[0x4f0 - 0x4d0 - sizeof(BoolOptionValue)];
    OptionValue v4f0;
    char pad4[0x93c - 0x4f0 - sizeof(OptionValue)];
    bool unk93C;
};

extern CClientOptions* g_ClientOptions;
extern CClientOptions* g_ClientOptionsDefaults;
extern bool g_frameEffectsEnabled;

void __cdecl SetTextureQuality(int level);
void __cdecl SetGraphicsDetailLevel(int level);

class Renderer {
public:
    static void __cdecl AutoDetectVideoSettings();
};

// FUNCTION: 0x004590B0
void __cdecl Renderer::AutoDetectVideoSettings()
{
    CClientOptions* g = g_ClientOptions;
    bool apply = true;
    if (g != 0) {
        if (g->unk93C) apply = false;
        bool fx = true;
        unsigned int mem = D3DDriver::D3DGraphicsDriverManager::Get()->GetMaxTextureSize();
        int level;
        int detail;
        if (mem > 0x100) {
            level = 2;
            detail = (mem > 0x200) + 2;
        } else if (mem < 0x100) {
            detail = 0;
            level = 0;
            fx = false;
        } else {
            detail = 1;
            level = 1;
        }
        if (apply) {
            SetTextureQuality(level);
            SetGraphicsDetailLevel(detail);
            g_frameEffectsEnabled = fx;
            g->v4f0.Set(detail);
            g->v4a0.Set(level);
            g->v4c0.Set(fx);
        }
        CClientOptions* d = g_ClientOptionsDefaults;
        d->v4f0.Set(detail);
        d->v4a0.Set(level);
        d->v4c0.Set(fx);
        d->v4d0.Set(false);
    }
}
