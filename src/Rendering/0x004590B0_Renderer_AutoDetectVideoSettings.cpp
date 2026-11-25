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

#include "CClientOptions.h"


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
            g->graphicsDetailLevel.Set(detail);
            g->texturePack.Set(level);
            g->enableFrameBufferEffects.Set(fx);
        }
        CClientOptions* d = g_ClientOptionsDefaults;
        d->graphicsDetailLevel.Set(detail);
        d->texturePack.Set(level);
        d->enableFrameBufferEffects.Set(fx);
        d->antialiasingLevel.Set(false);
    }
}
