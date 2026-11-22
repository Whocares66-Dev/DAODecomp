// Candidate for 0x00412EB0 EclipseGame::Update

#include "Multithreading/SynchSafeDeleteQueue.h"  // verified class header (tools/adopt.py)
// Isolate the manager header's legacy STL stand-ins from the real STL
// already included by SynchSafeDeleteQueue.h. No STL members are used here.
#define std ThreadManagerLegacyStd
#include "Multithreading/ThreadManager.h"  // verified class header (tools/adopt.py)
#undef std
class OnlineFeatures {
public:
    char pad0[0xed];
    unsigned char fED;
    void Update();
};

class AddInsManager {
public:
    void WriteAddInsXmlIfDirty();
};

namespace Graphics {
class GraphicsDriver {
public:
    void ApplyBrightnessContrastGamma(float brightness, float contrast, float gamma);
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual Graphics::GraphicsDriver* unk1C();
    static D3DGraphicsDriverManager* Get();
};
}

class CClientOptions {
public:
    float GetGamma();
};

class IGUISystem {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34(int id);
};

class CClientExoApp {
public:
    char pad0[0x158];
    IGUISystem* guiSystem;
    bool FrameUpdate();
    void SendResumeGame();
    void SendLoadExternalSave(void* path);
};

namespace ECResMan {
class ResMan {
public:
    void SweepClosedSources(int flag);
};
ResMan* Manager();
}

namespace Core {
template<class T> class ListQueue {
public:
    int pad[4];
    void ExecuteAndDeleteAll();
};
}

namespace Eclipse {
class PlatformWin32 {
public:
    virtual void unk0();
    virtual bool IsWindowActive();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual bool PumpMessages(int* exitCode);
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void ApplyPendingDisplayMode();
};
}

class GraphicsDevice {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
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
    virtual bool unk48();
    virtual void unk4C();
    virtual void unk50(bool b);
    virtual void unk54(bool b);
};

extern GraphicsDevice* g_graphics;
extern CClientExoApp* g_clientExoApp;
extern CClientOptions* g_ClientOptions;
extern unsigned char g_removeQueuedSceneObjectsEnabled;

class EclipseGame {
public:
    char pad0[0xc4];
    int exitCodeField;                       // +0xc4
    Eclipse::PlatformWin32* platform;        // +0xc8
    char pad_cc;
    unsigned char unkCD;                     // +0xcd
    unsigned char unkCE;                     // +0xce
    char pad1[0x19c - 0xcf];
    int unk19C;                              // +0x19c
    int unk1A0[(0x1c4 - 0x1a0) / 4];         // +0x1a0
    char pad2[0x1e8 - 0x1c4];
    int unk1E8;                              // +0x1e8
    char pad3[0x1ed - 0x1ec];
    unsigned char unk1ED;                    // +0x1ed
    char pad4[0x25c - 0x1ee];
    int unk25C;                              // +0x25c
    Core::ListQueue<void*> list260;                 // +0x260

    bool UpdateRenderTimer();
    bool IsInputSuspended();
    void DispatchInput();
    void FrameStep();
    void PauseWhileChunksPending();
    void RemoveQueuedSceneObjects();
    OnlineFeatures* GetOnlineFeatures();
    AddInsManager* GetAddInManager();
    bool Update();
};

// FUNCTION: 0x00412EB0
bool EclipseGame::Update()
{
    if (unkCD == 1) {
        return false;
    }
    OnlineFeatures* p = GetOnlineFeatures();
    OnlineFeatures* volatile of = p;
    p->Update();
    GetAddInManager()->WriteAddInsXmlIfDirty();
    if (unkCE != 0) {
        D3DDriver::D3DGraphicsDriverManager* m = D3DDriver::D3DGraphicsDriverManager::Get();
        m->unk1C()->ApplyBrightnessContrastGamma(0.0f, 0.0f, g_ClientOptions->GetGamma());
        unkCE = 0;
    }
    bool pumped = platform->PumpMessages(&exitCodeField);
    if (!IsInputSuspended()) {
        DispatchInput();
    }
    ECResMan::Manager()->SweepClosedSources(1);
    if (unk1ED == 1) {
        unk1ED = 0;
        g_graphics->unk4C();
    }
    platform->ApplyPendingDisplayMode();
    bool bl = UpdateRenderTimer();
    if (g_removeQueuedSceneObjectsEnabled == 1) {
        RemoveQueuedSceneObjects();
    }
    if (bl) {
        if (g_clientExoApp->FrameUpdate()) goto quit;
        bool shutdown = reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get())->IsShuttingDown();
        if (!shutdown) pumped = shutdown; else goto quit;
    }
    FrameStep();
    if (bl) {
        g_graphics->unk50(true);
    }
    PauseWhileChunksPending();
    if (!platform->IsWindowActive()) {
        if (g_graphics->unk48()) {
            goto skip;
        }
    }
    if (!IsInputSuspended()) {
        g_graphics->unk54(true);
    }
skip:
    Multithreading::SynchSafeDeleteQueue::Get()->DeleteUnreferenced(0);
    if (unk19C == 1) {
        unk19C = 0;
        g_clientExoApp->SendResumeGame();
        unk1E8 = 1;
    } else if (unk19C == 2) {
        unk19C = 0;
        g_clientExoApp->SendLoadExternalSave(&unk1A0);
        unk1E8 = 1;
    } else if (unk19C == 3) {
        unk19C = 0;
        if (of->fED != 0 && g_clientExoApp != 0) {
            IGUISystem* gui = g_clientExoApp->guiSystem;
            if (gui) gui->unk34(0x31);
        }
    }
    list260.ExecuteAndDeleteAll();
    unk25C = unk25C + 1;
    return pumped == false;
quit:
    unkCD = 1;
    return false;
}
