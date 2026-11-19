// Candidate for 0x005DDA30 CClientOptions::ApplyAudioOptions.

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

class Graphics {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf2A();
    virtual void vf2B();
    virtual void vf2C();
    virtual void vf2D();
    virtual void vf2E();
    virtual void vf2F();
    virtual GraphicsSub* vf30();
};

extern Graphics* g_graphics;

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
    if (g_graphics->vf30() != 0) {
        g_graphics->vf30()->Apply(enabled);
    }
    ((SoundManager*)SoundManager::Get())->ApplyVolumeOptions(&blk);
}
