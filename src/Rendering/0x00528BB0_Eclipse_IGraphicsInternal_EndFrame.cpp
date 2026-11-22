#include "Eclipse/IGraphics.h"
#include "IGameRenderOperation.h"
// Candidate for 0x00528BB0 Eclipse::IGraphicsInternal::EndFrame.

namespace std {
struct wstring {
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task();
    char pad0[0x14];
};
class ThreadManager {
public:
    static ThreadManager* Get();
    bool RemoveTask(Task* task);
    bool QueueTask(Task* waiter, Task* task);
};
}

namespace Eclipse {
class UpdateAndRenderLoadingGUITask : public Multithreading::Task {
public:
    UpdateAndRenderLoadingGUITask() : Multithreading::Task(2) { flag18 = false; }
    virtual ~UpdateAndRenderLoadingGUITask();
    bool flag18;
};
}

struct Quad { int a,b,c,d; Quad(int x=0, int y=0, int z=0, int w=0) : a(x),b(y),c(z),d(w) {} };
namespace Renderer {
class ShaderParameter;
class Renderer {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void RenderMovieFrame();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void PresentSurface();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void* Get();
    virtual void slot12();
    virtual void* slot13();
    void Clear();
    void BeginRender(void* camera);
    void EndRender(void* camera);
    void QueueScreenshot(const ShaderParameter& param);
};

class ShaderParameter {
public:
    ShaderParameter(std::wstring n, int a7, int a8, Quad area, int a13, unsigned char a14, int a15);
    std::wstring name;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    unsigned char unk38;
    int unk3C;

};

void* __cdecl ResolveCamera(void* node);
namespace ShadowMaps {
bool __cdecl IsEnabled();
void __cdecl SetEnabled(unsigned char enabled);
void __cdecl Update(void* a, void* b);
}
}

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
};
}

class Stub {
public:
    void NoOp();
    void* GetDword_0xC0();
};

namespace Graphics {
class GraphicsDriver {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void BindSwapSurface(void* surface);
};
}

namespace Graphics {
class ISceneInstance {
public:
    bool IsActive();
    char pad0[0x11];
    unsigned char drawOnce;
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    T& operator[](unsigned i) { if (i < size()) return std::vector<T>::operator[](i); return s_default; }
    static T s_default;
};
}

class Core {
public:
    std::vector<int> values;
    template<class T> void GetVectorRange(T** outBegin, T** outEnd);
};

namespace Eclipse {
class IGraphicsInternal : public IGraphics {
public:
    void EndFrame(bool present);
    virtual void SaveScreenshots();
    char pad4[0x54];                                  // +0x4 .. +0x57
    Graphics::ISceneInstance* field58;                                    // +0x58
    Renderer::Renderer* renderer;                     // +0x5C
    int unk60;
    ECBase::ECDynArray<Graphics::ISceneInstance*> offscreenScenes;
    char pad74[0x48];
    Graphics::GraphicsDriver* renderThreadDriver;     // +0xBC
    char padC0[0x54];
    unsigned char gameRenderingFlag;                  // +0x114
    bool f_115;                                       // +0x115
    char pad116[0x6];
    Core vecRange;                 // +0x11C
    std::wstring screenshotName;                      // +0x12C
    int f148;                                         // +0x148
    int f14C;                                         // +0x14C
    int f150;                                         // +0x150
    unsigned char hideInterface;                      // +0x154

    static bool s_worldVisible;

    void DrawVignette();
    void RenderScene(Graphics::ISceneInstance* scene);
    void DisplayMovies();
    bool DrawGuiMovies();
    void DrawOverlaySceneAndConsole();
};
}

extern bool g_frameEffectsEnabled;
extern unsigned char* g_currentFrameBufferEffects;
extern unsigned char DAT_00C1EAD4;
extern unsigned char g_finalScenePass;
extern unsigned char* g_GUISystem;
extern std::wstring g_emptyString;

template<class T> void Core::GetVectorRange(T** outBegin, T** outEnd)
{
    if (values.size() != 0) {
        *outBegin = (T*)values.first;
        *outEnd = (T*)values.last;
    } else {
        *outBegin = 0;
        *outEnd = 0;
    }
}

// FUNCTION: 0x00528BB0
void Eclipse::IGraphicsInternal::EndFrame(bool present)
{
    static int s_scenesRendered;
    unsigned char fbFlagSaved;
    bool frameEffectsSaved;
    unsigned char dat1ead4Saved;
    bool shadowsWere;
    bool scenesFlag;
    unsigned int i;
    Graphics::ISceneInstance** begin;
    Graphics::ISceneInstance* scene;
    Graphics::ISceneInstance** pp;
    void* p;

    frameEffectsSaved = g_frameEffectsEnabled;
    shadowsWere = Renderer::ShadowMaps::IsEnabled();
    fbFlagSaved = (g_currentFrameBufferEffects != 0) ? g_currentFrameBufferEffects[0x10] : 0;
    dat1ead4Saved = DAT_00C1EAD4;
    Renderer::ShadowMaps::SetEnabled(0);
    g_frameEffectsEnabled = false;
    if (g_currentFrameBufferEffects != 0)
        g_currentFrameBufferEffects[0x10] = 0;
    DAT_00C1EAD4 = 0;
    scenesFlag = f_115;
    f_115 = false;
    renderThreadDriver->BeginScene();
    ((Stub*)TexManager::TextureManager::Get())->NoOp();

    for (i = 0; i < offscreenScenes.size(); ++i) {
        scene = offscreenScenes[i];
        if (scenesFlag) scene->drawOnce = 1;
        if (scene->IsActive()) {
            ++s_scenesRendered;
            g_finalScenePass = 0;
            RenderScene(offscreenScenes[i]);
        }
    }


    Renderer::ShadowMaps::SetEnabled(shadowsWere);
    g_frameEffectsEnabled = frameEffectsSaved;
    if (g_currentFrameBufferEffects != 0)
        g_currentFrameBufferEffects[0x10] = fbFlagSaved;
    DAT_00C1EAD4 = dat1ead4Saved;
    Renderer::ShadowMaps::Update(field58, Renderer::ResolveCamera(((Stub*)field58)->GetDword_0xC0()));
    if (gameRenderingFlag == 0)
        renderer->Clear();
    renderer->BeginRender(((Stub*)field58)->GetDword_0xC0());
    if (s_worldVisible) {
        if (gameRenderingFlag != 0)
            g_finalScenePass = 1;
        RenderScene(field58);
    }
    bool screenshotSaved = false;
    if (gameRenderingFlag != 0) {
        if (g_GUISystem[0x7c] != 0)
            DrawVignette();
        if (*(int*)((char*)&screenshotName + 0x14) != 0) {
            if (renderer != 0) {
                renderer->QueueScreenshot(Renderer::ShaderParameter(screenshotName, f148, f14C, Quad(), f150, 1, 4));
                SaveScreenshots();
                screenshotSaved = true;
                hideInterface = 0;
            }
            screenshotName = g_emptyString;
            f148 = 0;
            f14C = 0;
            f150 = 0;
        }
        DisplayMovies();
        if (renderer->Get() != 0)
            renderThreadDriver->BindSwapSurface(renderer->Get());
        DrawGuiMovies();
    }
    DrawOverlaySceneAndConsole();
    renderer->EndRender(((Stub*)field58)->GetDword_0xC0());
    {
        IGameRenderOperation** vbeg;
        IGameRenderOperation** vend;
        vecRange.GetVectorRange(&vbeg, &vend);
        IGameRenderOperation** q = vbeg;
        IGameRenderOperation** end = vend;
        for (; q < end; q++) {
            if (((unsigned char*)*q)[4])
                (*q)->Execute();
        }
    }
    renderThreadDriver->EndScene();
    if (!screenshotSaved)
        SaveScreenshots();
    if (present)
        renderer->PresentSurface();
}

