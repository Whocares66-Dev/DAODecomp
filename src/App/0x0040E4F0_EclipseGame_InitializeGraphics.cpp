#include <windows.h>
#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();



namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class Stub {
public:
    bool GetByte_0xC();
    void* GetAddress_0xC();
};

class CClientOptions {
public:
    char pad0[0x410];
    Stub f410;
    char pad1[0x420 - 0x411];
    SmartData::Attribute f420;
    char pad2[0x430 - 0x421];
    SmartData::Attribute f430;
    char pad3[0x4a0 - 0x431];
    SmartData::Attribute f4a0;
    char pad4[0x4c0 - 0x4a1];
    Stub f4c0;
    char pad5[0x4f0 - 0x4c1];
    SmartData::Attribute f4f0;
    char pad6[0x6e4 - 0x4f1];
    Stub f6e4;
    char pad7[0x6f4 - 0x6e5];
    Stub f6f4;
    char pad8[0x704 - 0x6f5];
    Stub f704;
    char pad9[0x724 - 0x705];
    Stub f724;
    char pad10[0x734 - 0x725];
    Stub f734;
    char pad11[0x75c - 0x735];
    Stub f75c;
    char pad12[0x76c - 0x75d];
    Stub f76c;
};

extern CClientOptions* g_ClientOptions;

namespace Eclipse {
class PlatformWin32 {
public:
    virtual void vf00();
    virtual void vf04();
    virtual char CreateMainWindow();
    virtual void vf0C();
    virtual unsigned int GetDword_0x48();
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
    virtual void vf40();
    virtual void vf44();
    virtual unsigned int vf48();
};
}

class IGraphicsInternal {
public:
    virtual void EnableGameRendering();
    virtual bool StartRenderer(unsigned int a, unsigned int b, unsigned int c, bool d, bool e, int f);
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
    virtual void GetFrequency();
    virtual void GetDword_0x50();
    virtual void vf44();
    virtual void IsFullScreen();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void SetFlag_BF7B74(unsigned char flag);
    virtual void SetSimplePixelShaders(unsigned char flag);
    virtual void SetFrameEffectsEnabled(unsigned char flag);
    virtual void vfAC();
    virtual void SetFlag_0xC7(unsigned char flag);
    virtual void SetIgnoreVoicePosition(unsigned char flag);
    virtual void SetString_0xD0(std::wstring* name);
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void SetClearColor(float* v);
};

extern IGraphicsInternal* g_graphics;
namespace Multithreading { unsigned int GetCurrentThreadId(); }
extern unsigned int g_graphicsThreadId;

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    void SetFlag_0xA9(unsigned char flag, void* name);
};
}

class GraphicsDriver {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1c();
    virtual void NoOp();
};
namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0c();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual GraphicsDriver* vf1c();
    static D3DGraphicsDriverManager* Get();
};
}

namespace EC {
class ChunkManager {
public:
    static void SetGlobalFlags(unsigned int bits);
    static void ClearGlobalFlags(unsigned int bits);
};
}

class EngineServices {
public:
    static EngineServices* Get();
    unsigned char GetByte_0xE4();
};

namespace GUI {
void InstallScaleformAllocators();
}

class EclipseGame {
public:
    char pad0[0xc8];
    Eclipse::PlatformWin32* platform;
    char pad1[0x198 - 0xcc];
    unsigned char f198;
    unsigned char f199;
    char pad2[0x210 - 0x19a];
    unsigned int f210;
    unsigned int f214;
    bool InitializeGraphics();
    static EclipseGame* Get();
    void CreateScenes();
};

void SetGraphicsDetailLevel(int level);
void __cdecl SetTextureQuality(int level);

// FUNCTION: 0x0040E4F0
bool EclipseGame::InitializeGraphics()
{
    bool d410;
    bool uVar3;
    int iStack44;
    int iVar6;
    int iVar7;
    unsigned int uVar5;
    char cVar2;
    CClientOptions* opts;
    bool b30;
    float v[4];

    GUI::InstallScaleformAllocators();
    cVar2 = platform->CreateMainWindow();
    if (cVar2 == 1) {
        g_graphics->EnableGameRendering();
        g_graphics->GetFrequency();
        g_graphics->GetDword_0x50();
        g_graphics->IsFullScreen();
        b30 = (EngineServices::Get()->GetByte_0xE4() == 0);
        opts = g_ClientOptions;
        d410 = opts->f410.GetByte_0xC();
        iStack44 = opts->f420.Get();
        iVar6 = opts->f430.Get();
        if (f210 > 0) {
            iStack44 = f210;
        }
        if (f214 > 0) {
            iVar6 = f214;
        }
        g_graphicsThreadId = Multithreading::GetCurrentThreadId();
        iVar7 = opts->f4f0.Get();
        if (iVar7 < 0) {
            iVar7 = 0;
        } else if (iVar7 > 3) {
            iVar7 = 3;
        }
        SetGraphicsDetailLevel(iVar7);
        iVar7 = opts->f4a0.Get();
        SetTextureQuality(iVar7);
        uVar3 = opts->f76c.GetByte_0xC();
        g_graphics->SetIgnoreVoicePosition(uVar3);
        uVar3 = opts->f6e4.GetByte_0xC();
        g_graphics->SetFlag_0xC7(uVar3);
        std::wstring name(*(std::wstring*)opts->f734.GetAddress_0xC());
        g_graphics->SetString_0xD0(&name);
        IGraphicsInternal* gfx = g_graphics;
        uVar5 = platform->GetDword_0x48();
        cVar2 = gfx->StartRenderer(uVar5, iStack44, iVar6, d410, b30, 0);
        if (f198 != 0) {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 1.0f;
            v[3] = 1.0f;
            g_graphics->SetClearColor(v);
        } else if (f199 != 0) {
            v[0] = 0.0f;
            v[1] = 1.0f;
            v[3] = 1.0f;
            v[2] = 0.0f;
            g_graphics->SetClearColor(v);
        }
        if (cVar2 != 0) {
            EclipseGame::Get()->CreateScenes();
            D3DDriver::D3DGraphicsDriverManager::Get()->vf1c()->NoOp();
            d410 = opts->f6f4.GetByte_0xC();
            g_graphics->SetFlag_BF7B74(d410);
            d410 = opts->f704.GetByte_0xC();
            g_graphics->SetSimplePixelShaders(!d410);
            if (opts->f724.GetByte_0xC()) {
                EC::ChunkManager::SetGlobalFlags(1);
            } else {
                EC::ChunkManager::ClearGlobalFlags(1);
            }
            d410 = opts->f4c0.GetByte_0xC();
            g_graphics->SetFrameEffectsEnabled(d410);
            d410 = opts->f75c.GetByte_0xC();
            TexManager::TextureManager::Get()->SetFlag_0xA9(d410, 0);
            return true;
        }
    }
    return false;
}
