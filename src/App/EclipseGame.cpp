#include "EclipseGame.h"
#include "WorldDatabase.h"
#include "CClientExoApp.h"
#include "SoundManager.h"
#include "InputMapper.h"
#include "Eclipse/PlatformWin32.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EngineServices.h"
#include <string>
#include "ECBase/ECString.h"
#include "Multithreading/ScopedLock.h"
#include <CNetLayer.h>
#include "ModuleResourceManager.h"
#include <windows.h>
#include "Multithreading/Mutex.h"
#include <list>
#include <vector>
#include <wctype.h>
#include <xstring>
#include <xlocale>
#include <sstream>
#include <memory>
#include "GraphicsStructures/SceneCamera.h"
#include "ECBase/ECList.h"

extern int g_eclipseGame;

extern Eclipse::IGraphicsInternal* g_graphics;

extern int g_addInsManager;

extern int g_onlineFeatures;

void operator delete(void* p);

extern EngineServices* g_services;

template <> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);

template <> std::basic_string<wchar_t>::~basic_string();

template <> std::basic_string<wchar_t>::basic_string();

namespace Physics {
class PhysicsManager
{
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual bool Shutdown();
    static PhysicsManager* Get();
};
}


namespace FacialAnimation {
class FacialAnimationManager
{
public:
    static FacialAnimationManager* Get();
    virtual void unk0();
    virtual void unk4();
    virtual bool unk8();
};
}


class Disposable
{
public:
    virtual ~Disposable() { }
};

class AddInsManager
{
public:
    void SetTextureQualitySources(int quality);
};

extern int g_resourceSourceSkipNames;

class TextureStringStorage
{
public:
    __forceinline TextureStringStorage(const wchar_t* text) { get().ECBase::ECString::ECString(text); }
    __forceinline ~TextureStringStorage() { get().~ECString(); }
    __forceinline ECBase::ECString& get() { return *reinterpret_cast<ECBase::ECString*>(words); }
    __forceinline operator ECBase::ECString&() { return get(); }

private:
    unsigned words[sizeof(ECBase::ECString) / sizeof(unsigned)];
};

class StringConcat
{
public:
    TextureStringStorage FUN_004C3420(const wchar_t*) const;
    TextureStringStorage FUN_004C3360(const ECBase::ECString&) const;
};

namespace ECResMan {
class ResMan
{
public:
    bool ReleaseSource(ECBase::ECString& name);
    void AddSource(ECBase::ECString& name, bool flag, int size, void* skip, int p, int u10, int u12);
};
}


namespace ECResMan {
ResMan* Manager();
}


namespace ECFileAccess {
class Aliases
{
public:
    static Aliases* Get();
    bool Add(ECBase::ECString& name, ECBase::ECString& path);
    bool Remove(ECBase::ECString& name);
};
}


class OnlineFeatures
{
public:
    static void* GetLocaleLanguageCode();
    bool Initialize(void* arg);
};

namespace Eclipse {
void __cdecl DestroyGraphics();
}


extern wchar_t DAT_00ADEE0C[];

__forceinline wchar_t CommandLineCharAt(const ECBase::ECString* s, unsigned p)
{
    if (p <= s->GetLength())
        return s->textref()[p];
    return 0;
}

namespace std {
template<> void list<void*>::push_back(void* const& value);
}


extern float g_cameraFarClipDistance;

void* operator new(unsigned int);

void operator delete(void*);

class SceneCameraName : public ECBase::ECString { public: __forceinline SceneCameraName(const wchar_t* s) : ECBase::ECString(s) {} };

__forceinline void SetCameraViewport(Graphics::ICamera* camera, Eclipse::IGraphicsInternal* graphics) { camera->SetViewport(0, 0, graphics->vf40(), graphics->GetFrequency()); }

// From src/App/0x00401BD0_EclipseGame_RequestExit.cpp
// FUNCTION: 0x00401BD0
void EclipseGame::RequestExit(int exitCode)
{
    Multithreading::ScopedLock lock(&mutex90, false);
    lock.Lock(-1);
    exitCodeField = exitCode;
    unkCD = 1;
}

// From src/App/0x00401F30_EclipseGame_Get.cpp
// FUNCTION: 0x00401F30
EclipseGame* EclipseGame::Get()
{
    return (EclipseGame*)(g_eclipseGame);
}

// From src/App/0x00401FB0_EclipseGame_InitializeWorldDatabase.cpp
// FUNCTION: 0x00401FB0
bool EclipseGame::InitializeWorldDatabase()
{
    WorldDatabase::CreateInstance();
    return true;
}

// From src/App/0x00401FC0_EclipseGame_ShutdownWorldDatabase.cpp
// FUNCTION: 0x00401FC0
bool EclipseGame::ShutdownWorldDatabase()
{
    WorldDatabase::DestroyInstance();
    return true;
}

// From src/App/0x00401FE0_EclipseGame_ShutdownPhysics.cpp
// FUNCTION: 0x00401FE0
bool EclipseGame::ShutdownPhysics()
{
    return Physics::PhysicsManager::Get()->Shutdown();
}

// From src/App/0x00401FF0_EclipseGame_InitializeFacialAnimation.cpp
// FUNCTION: 0x00401FF0
bool EclipseGame::InitializeFacialAnimation()
{
    return FacialAnimation::FacialAnimationManager::Get()->unk8();
}

// From src/App/0x00402060_EclipseGame_InitializeGUISounds.cpp
// FUNCTION: 0x00402060
bool EclipseGame::InitializeGUISounds()
{
    return g_clientExoApp->InitializeGUISounds();
}

// From src/App/0x00402070_EclipseGame_ShutdownGUI.cpp
// FUNCTION: 0x00402070
bool EclipseGame::ShutdownGUI()
{
    g_clientExoApp->DestroyGUISystem();
    return true;
}

// From src/App/0x00402080_EclipseGame_ShutdownSound.cpp
// FUNCTION: 0x00402080
bool EclipseGame::ShutdownSound()
{
    SoundManager* sm = (SoundManager*)SoundManager::Get();
    sm->Shutdown();
    return true;
}

// From src/App/0x00402090_EclipseGame_ShutdownGame.cpp
// FUNCTION: 0x00402090
bool EclipseGame::ShutdownGame()
{
    CNetLayer* net = g_clientExoApp->netLayer;
    if (net != 0) {
        net->DisconnectIfConnected();
    }
    g_clientExoApp->ShutdownGame();
    if (timerB4 != 0) {
        delete timerB4;
    }
    timerB4 = 0;
    if (timerB8 != 0) {
        delete timerB8;
    }
    timerB8 = 0;
    return true;
}

// From src/App/0x004025B0_EclipseGame_DispatchInput.cpp
// FUNCTION: 0x004025B0
void EclipseGame::DispatchInput()
{
    InputMapper::Get()->Dispatch();
}

// From src/App/0x004027C0_EclipseGame_GetClientRect.cpp
// FUNCTION: 0x004027C0
void* EclipseGame::GetClientRect(void* out)
{
    platform->GetClientRect((int*)(out));
    return out;
}

// From src/App/0x004027E0_EclipseGame_SetDisplayMode.cpp
// FUNCTION: 0x004027E0
void EclipseGame::SetDisplayMode(int width, int height, bool fullscreen)
{
    platform->SetPendingDisplayMode(width, height, fullscreen);
}

// From src/App/0x004028C0_EclipseGame_SetCurrentScene.cpp
// FUNCTION: 0x004028C0
void EclipseGame::SetCurrentScene(void* scene)
{
    if (scene == 0) {
        g_graphics->SetCurrentScene((Graphics::ISceneInstance*)mainScene);
        return;
    }
    g_graphics->SetCurrentScene((Graphics::ISceneInstance*)scene);
}

// From src/App/0x004028F0_EclipseGame_GetAddInManager.cpp
// FUNCTION: 0x004028F0
AddInsManager* EclipseGame::GetAddInManager()
{
    return (AddInsManager*)(&g_addInsManager);
}

// From src/App/0x00402900_EclipseGame_GetOnlineFeatures.cpp
// FUNCTION: 0x00402900
OnlineFeatures* EclipseGame::GetOnlineFeatures()
{
    return (OnlineFeatures*)(&g_onlineFeatures);
}

// From src/App/0x00402CB0_EclipseGame_ShutdownUtilities.cpp
// FUNCTION: 0x00402CB0
bool EclipseGame::ShutdownUtilities()
{
    if (g_services != 0) {
        delete g_services;
        g_services = 0;
    }
    return true;
}

// From src/App/0x00402E30_EclipseGame_SetTextureQuality.cpp
// FUNCTION: 0x00402E30
void EclipseGame::SetTextureQuality(int level)
{
    int old = this->level;
    if (old != level) {
        if (!str4.empty()) {
            {
                TextureStringStorage s(L"PATCH_TEXTURES:");
                ECResMan::Manager()->ReleaseSource(s);
            }
            {
                TextureStringStorage s(L"TEXTURES:");
                ECResMan::Manager()->ReleaseSource(s);
            }
            {
                TextureStringStorage s(L"PATCH_TEXTURES");
                ECFileAccess::Aliases::Get()->Remove(s);
            }
            {
                TextureStringStorage s(L"TEXTURES");
                ECFileAccess::Aliases::Get()->Remove(s);
            }
        }
        this->level = level;
        switch (level) {
        case 2:
            str4.Assign(L"high");
            break;
        default:
            str4.Assign(L"medium");
            break;
        }
        {
            TextureStringStorage s(L"PATCH_TEXTURES");
            ECFileAccess::Aliases::Get()->Add(s,
                ((const StringConcat&)((const StringConcat&)((const StringConcat&)str20)
                                           .FUN_004C3420(L"packages\\core\\textures\\patch_"))
                        .FUN_004C3360(str4))
                    .FUN_004C3420(L"\\"));
        }
        {
            TextureStringStorage s(L"TEXTURES");
            ECFileAccess::Aliases::Get()->Add(s,
                ((const StringConcat&)((const StringConcat&)((const StringConcat&)str20)
                                           .FUN_004C3420(L"packages\\core\\textures\\"))
                        .FUN_004C3360(str4))
                    .FUN_004C3420(L"\\"));
        }
        {
            TextureStringStorage s(L"TEXTURES:");
            ECResMan::Manager()->AddSource(s, true, 0x186a3, &g_resourceSourceSkipNames, 0, 0, 0);
        }
        {
            TextureStringStorage s(L"PATCH_TEXTURES:");
            ECResMan::Manager()->AddSource(s, true, 0xc351, &g_resourceSourceSkipNames, 0, 1, 0);
        }
        CClientExoApp* app = g_clientExoApp;
        if (app != 0) {
            ModuleResourceManager* mrm = app->moduleResourceManager;
            if (mrm != 0)
                mrm->SwitchTextureQuality(old, level);
        }
        GetAddInManager()->SetTextureQualitySources(level);
    }
}

// From src/App/0x00403220_EclipseGame_InitializeOnlineFeatures.cpp
// FUNCTION: 0x00403220
bool EclipseGame::InitializeOnlineFeatures()
{
    return ((OnlineFeatures*)GetOnlineFeatures())->Initialize(OnlineFeatures::GetLocaleLanguageCode());
}

// From src/App/0x00406E10_EclipseGame_EclipseGame.cpp
// FUNCTION: 0x00406E10
EclipseGame::~EclipseGame()
{
    CClientExoApp::DestroyInstance();
    Eclipse::DestroyGraphics();
}

// From src/App/0x00407E30_EclipseGame_ProcessCommandLine.cpp
// FUNCTION: 0x00407E30
void EclipseGame::ProcessCommandLine(ECBase::ECString* commandLine, bool applyDirs)
{
    unsigned end = commandLine->size();
    unsigned p = 0;
    do {
        __pragma(inline_depth(0)) p = commandLine->find(L'-', p);
        __pragma(inline_depth(255)) if (p == 0xffffffff) return;
        {
            ECBase::ECString key;
            ECBase::ECString value;
            ++p;
            while (p != end) {
                if (!iswalnum(CommandLineCharAt(commandLine, p))) {
                    if (p != end && CommandLineCharAt(commandLine, p) == L'=') {
                        ++p;
                        while (p != end && !(CommandLineCharAt(commandLine, p) == L'-')) {
                            value.append(1, CommandLineCharAt(commandLine, p));
                            ++p;
                        }
                        __pragma(inline_depth(0)) value = value.Trim(DAT_00ADEE0C);
                        __pragma(inline_depth(255))
                    }
                    break;
                }
                key.append(1, CommandLineCharAt(commandLine, p));
                ++p;
            }
            ProcessCommandLineOption(&key, &value, applyDirs);
        }
    } while (p != 0xffffffff && p != end);
}

// FUNCTION: 0x0040AE60
Graphics::ISceneInstance* EclipseGame::CreateScene(bool createGuiScene, bool arg2)
{
 Graphics::ISceneInstance* scene = g_graphics->CreateScene();
 void* sceneValue = scene;
 if (createGuiScene || !mainScene) {
  Graphics::ICamera* camera = new GraphicsStructures::SceneCamera(&SceneCameraName(L"SceneCamera"), true, 0);
  scene->SetCamera(camera, true, true);
  if (arg2) camera->CreateGuiScene();
  else camera->SetScene((Graphics::ISceneInstance *)(guiScene));
  camera->SetFieldOfView(1.25f);
  camera->SetNearFar(0.15000000596046448f, g_cameraFarClipDistance);
  SetCameraViewport(camera, g_graphics);
 } else {
  scene->SetCamera(mainScene->GetCamera(), false, true);
 }
 scenes.push_back(sceneValue);
 return scene;
}

// From src/App/0x005DD7D0_EclipseGame_GetVOLanguageOverride.cpp
// FUNCTION: 0x005DD7D0
ECBase::ECString EclipseGame::GetVOLanguageOverride()
{
    return voLanguage;
}

// From src/App/0x005DD800_EclipseGame_GetLocaleOverride.cpp
// FUNCTION: 0x005DD800
ECBase::ECString EclipseGame::GetLocaleOverride()
{
    return locale;
}

// From src/App/0x0068CD60_EclipseGame_IsCapturingMovie.cpp
// FUNCTION: 0x0068CD60
int EclipseGame::IsCapturingMovie()
{
    if (unk254 != 0.0f) {
        return 1;
    }
    return 0;
}

// From src/App/0x006C5310_EclipseGame_SetStartupScript.cpp
// FUNCTION: 0x006C5310
void EclipseGame::SetStartupScript(ECBase::ECString script)
{
    startupScript = script;
}

// From src/App/0x006C5370_EclipseGame_GetStartupScript.cpp
// FUNCTION: 0x006C5370
ECBase::ECString EclipseGame::GetStartupScript()
{
    return startupScript;
}
