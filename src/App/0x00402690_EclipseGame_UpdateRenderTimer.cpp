// Candidate for 0x00402690 EclipseGame::UpdateRenderTimer

class Disposable {
public:
    virtual void unk0();
    virtual float unk4(float f);
    virtual float unk8();
    virtual void unkC();
    virtual void unk10();
    virtual float unk14();
};

class GraphicsDevice {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual bool unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64(float f);
    virtual void unk68(double d);
};

extern GraphicsDevice* g_graphics;
extern float g_framesPerSecond;
extern float g_soundCpuUsage;
extern const double DAT_00ADE210;

class SoundManager {
public:
    static void* Get();
    bool GetCPUUsage(void* dsp, void* stream, void* update, void* total);
};

class EclipseGame {
public:
    bool UpdateRenderTimer();
    char pad0[0xb8];
    Disposable* unkB8;
    char pad1[0xc0 - 0xbc];
    float unkC0;
    char pad2[0x254 - 0xc4];
    float unk254;
};

// FUNCTION: 0x00402690
bool EclipseGame::UpdateRenderTimer()
{
    unkB8->unk4(unk254);
    float tmp = unkB8->unk8();
    unkC0 = tmp;
    g_graphics->unk64(tmp);
    GraphicsDevice* gfx = g_graphics;
    gfx->unk68((double)unkB8->unk14());
    if (unkC0 != 0.0f) {
        tmp = g_framesPerSecond;
        tmp = tmp + unkC0 * (1.0f / unkC0 - tmp);
        if (tmp < DAT_00ADE210) {
            g_framesPerSecond = 0.0f;
        } else {
            g_framesPerSecond = tmp;
        }
        tmp = 0.0f;
        ((SoundManager*)SoundManager::Get())->GetCPUUsage(0, 0, 0, &tmp);
        g_soundCpuUsage = tmp;
        return true;
    }
    return false;
}
