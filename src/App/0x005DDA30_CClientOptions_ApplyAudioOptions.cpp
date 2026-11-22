// Candidate for 0x005DDA30 CClientOptions::ApplyAudioOptions.

#include "Graphics.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphics.h"
namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
};
}

class Stub {
public:
    float GetFloat_0xC();
    char GetByte_0xC();
};

class SoundManager {
public:
    static void* Get();
    void ApplyVolumeOptions(void* settings);
};

class GraphicsSub {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void Apply(bool on);
};

extern Eclipse::IGraphics* g_graphics;

class CClientOptions : public SmartData::SmartObject {
public:
    CClientOptions(const CClientOptions& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientOptions();
    void ApplyAudioOptions();
    char pad1[0x940 - 0x58];
};

struct AudioBlock {
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char pad;
    float gamma;
    float f2;
    float f3;
};

// FUNCTION: 0x005DDA30
void CClientOptions::ApplyAudioOptions()
{
    AudioBlock blk;
    blk.gamma = ((Stub*)((char*)this + 0x390))->GetFloat_0xC();
    unsigned char a = ((Stub*)((char*)this + 0x3A0))->GetByte_0xC();
    blk.a = a;
    blk.f3 = ((Stub*)((char*)this + 0x3B0))->GetFloat_0xC();
    blk.c = ((Stub*)((char*)this + 0x3C0))->GetByte_0xC();
    blk.f2 = ((Stub*)((char*)this + 0x3E0))->GetFloat_0xC();
    blk.b = ((Stub*)((char*)this + 0x3F0))->GetByte_0xC();
    bool enabled = true;
    float zero = 0.0f;
    if (a != 0 || blk.gamma <= zero) {
        enabled = false;
    }
    if (g_graphics->GetMoviePlayer() != 0) {
        ((GraphicsSub*)g_graphics->GetMoviePlayer())->Apply(enabled);
    }
    ((SoundManager*)SoundManager::Get())->ApplyVolumeOptions(&blk);
}
