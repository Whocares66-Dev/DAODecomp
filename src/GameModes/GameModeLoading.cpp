#include "GameModeLoading.h"
#include "GameModeLoadingState.h" // verified class header (tools/adopt.py)
#include "CCArea.h"
#include "CAmbientDialogManager.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "IGUISystem.h"
#include "LoadVFXTask.h"
#include "Stub.h"
#include <vector>
#include <hash_map>
#include "Resources.h"
#include "ArrivalPoint.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/Observable.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GameMode.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "Graphics/MaterialShaderManager.h"
#include "Animation/AnimationManager.h"
#include "Multithreading/SynchSafeDeleteQueue.h" // verified class header (tools/adopt.py)
#include "Graphics/MaterialStateManager.h" // verified class header (tools/adopt.py)
#include "Graphics/MaterialManager.h" // verified class header (tools/adopt.py)
#include "GameModeLoadingState.h"
#include "Eclipse/IGraphics.h"
#include "CCObject.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "EngineServices.h"
#include "ECLog.h"

extern "C" unsigned long __stdcall GetTickCount();
extern Eclipse::IGraphics* g_graphics;
template<> unsigned int std::vector<unsigned int>::size() const;

namespace TexManager
{
class TextureManager
{
public:
    static TextureManager* Get();
    void FUN_00845A50();
};
}

namespace GraphicsStructures
{
class GraphicsStructuresManager
{
public:
    static GraphicsStructuresManager* Get();
    virtual void vf00();
    virtual void vf04();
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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
};
}

#undef GetClassInfo
#undef RegisterClass
#define HasMember(arg)                                                                                                 \
    HasMember(arg);                                                                                                    \
    static const int hasMemberPureFlag
#define GetMemberId(arg)                                                                                               \
    GetMemberId(arg);                                                                                                  \
    static const int getMemberIdPureFlag
#undef GetMemberId
#undef HasMember

class CProjectileManager;

extern CClientExoApp* g_clientExoApp;

// From src/GameModes/0x006C51E0_GameModeLoading_IsFinished.cpp

// FUNCTION: 0x006C51E0
bool GameModeLoading::IsFinished()
{
    return state->begun == false;
}

// From src/GameModes/0x006C58D0_GameModeLoading_GetLoadKind.cpp
// FUNCTION: 0x006C58D0
unsigned short GameModeLoading::GetLoadKind()
{
    return loadKind;
}

// From src/GameModes/0x006C5E40_GameModeLoading_ResetWorldForLoad.cpp
// FUNCTION: 0x006C5E40
void GameModeLoading::ResetWorldForLoad()
{
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0) {
        CCArea* area = module->CurrentArea();
        if (area != 0) {
            area->SetSoundsAndMusicActive(false);
            area->RemoveAllEffects();
        }
    }
    VfxManager::Get()->DestroyAllEffects();
    // 0x00442940: a shared stub calling slot 1 (CProjectileManager::RemoveAllProjectiles) of its this
    reinterpret_cast<Stub*>(g_clientExoApp->projectileManager)->TailCallVirtual_0x4();
    CAmbientDialogManager::Get()->Clear(0xffffffff, true, 1);
    g_clientExoApp->guiSystem->vf12C();
}

// From src/GameModes/0x006C6330_GameModeLoading_GameModeLoading.cpp
// FUNCTION: 0x006C6330
GameModeLoading::~GameModeLoading()
{
    GameModeLoadingState* s = state;
    if (s != 0) {
        s->~GameModeLoadingState();
        ::operator delete(s);
        state = 0;
    }
}

// From src/GameModes/0x006C63F0_GameModeLoading_SetLoadKind.cpp
// FUNCTION: 0x006C63F0
bool GameModeLoading::SetLoadKind(unsigned short kind)
{
    loadKind = kind;
    switch (kind) {
    case 2:
    case 8:
        state->Begin();
        ((Stub*)state)->SetDword_0x64(1);
        SetScreen(0xe);
        return true;
    case 3:
        state->Begin();
        ((Stub*)state)->SetDword_0x70(1);
        SetScreen(0x24);
        return true;
    case 4:
        state->Begin();
        ((Stub*)state)->SetDword_0x6C(1);
        if (!UseWorldMapAsScreen()) {
            SetScreen(0xe);
        }
        break;
    case 5:
        state->Begin();
        ((Stub*)state)->SetDword_0x6C(1);
        if (!UseWorldMapAsScreen()) {
            SetScreen(0x21);
        }
        return true;
    case 6:
        BeginFade();
        return true;
    case 7:
        UseWorldMapAsScreen();
        state->Begin();
        return true;
    case 0:
    case 1:
        state->begun = false;
        return true;
    default:
        return false;
    }
    return true;
}

// From src/GameModes/0x006C5200_GameModeLoading_ReleaseGraphicsCaches.cpp
// FUNCTION: 0x006C5200
void GameModeLoading::ReleaseGraphicsCaches()
{
    TexManager::TextureManager::Get()->FUN_00845A50();
    if (Animation::AnimationManager::Get() != 0) {
        Animation::AnimationManager::Get()->PurgeReleased();
    }
    if (GraphicsStructures::GraphicsStructuresManager::Get() != 0) {
        GraphicsStructures::GraphicsStructuresManager::Get()->vf6C();
    }
    Graphics::MaterialManager::Get()->PurgeExpired();
    Graphics::MaterialStateManager::Get()->PurgeExpired();
    Graphics::MaterialShaderManager::Get()->PurgeReleased();
    Multithreading::SynchSafeDeleteQueue::Get()->DeleteUnreferenced(true);
}

// From src/GameModes/0x006C8420_GameModeLoading_UpdateLightLoading.cpp
// FUNCTION: 0x006C8420
void GameModeLoading::UpdateLightLoading()
{
    GameModeLoadingState* st = state;
    int fail = st->failCode;
    if (fail == 0) {
        ECBase::ECString a;
        switch (st->listSwapStep) {
        case 0: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 11:
            return;
        case 1:
            if (!Stub::ReturnFalse() && EngineServices::Get() != 0) {
                ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x708, 0x16, L"Area Transition - Start");
            }
            field13C = 5;
            field140 = GetTickCount();
            SendLoadFrameRateTelemetry();
            g_clientExoApp->SetPaused(1, 0);
            ResetWorldForLoad();
            st->SetListSwapStep(2);
            break;
        case 2:
            g_graphics->SetLoadingScreenRendering(true);
            st->SetListSwapStep(10);
            break;
        case 10:
            SwitchToArrivalArea();
            st->SetListSwapStep(0xd);
            // fall through
        case 0xd:
            if (!IsAnyObjectLoading()) {
                if (EclipseGame::Get() != 0) {
                    int sum = 0;
                    CCArea* area = g_clientExoApp->GetModule()->CurrentArea();
                    if (area != 0) {
                        CCArea* area2 = g_clientExoApp->GetModule()->CurrentArea();
                        ECBase::ECDynArray<unsigned int>* ids = &area2->objectIds;
                        unsigned int index = 0;
                        if (ids->size() > 0) {
                            do {
                                CClientExoApp* app = g_clientExoApp;
                                unsigned int* p = (unsigned int*)ids->At(index);
                                CCObject* obj = app->GetObjectById(*p);
                                if (obj != 0) {
                                    unsigned char r = obj->ShouldShowInteractiveEffect();
                                    sum += r;
                                }
                                index = index + 1;
                            } while (index < ids->size());
                        }
                        ECBase::ECString b;
                        ECBase::ECString::Format(&b, L"%s/%d", area->tag.c_str(), sum);
                        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x494e4c54, &b, 0);
                    }
                }
                PlaceParty();
                updateLod = true;
                st->SetListSwapStep(0xe);
            }
            break;
        case 0xe:
            g_clientExoApp->SetPaused(0, 0);
            arrivalPoint.areaTag.Assign(L"");
            st->SetAreaStep(1);
            SetLoadKind(6);
            if (!Stub::ReturnFalse() && EngineServices::Get() != 0) {
                ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x769, 0x16, L"Area Transition - End");
            }
            break;
        }
    }
}
