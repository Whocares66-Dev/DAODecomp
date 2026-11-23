#define LOCSTRING_GETTEXT_VOID

#include "EC/Cutscene/Actor/Action.h"
#define STDWSTRING_H
template<> std::wstring::~basic_string();
#include "LocString.h"

namespace ECBase {
struct ECString;
}

namespace FacialAnimation {
class FacialAnimationPlayer {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual bool StopAnimation(bool fadeOut, bool stopSound);
    virtual bool CancelFadeOut();
};
}

class SoundEventInstance {
public:
    unsigned char FreeEvent();
    void PinProject(bool pin);
    ~SoundEventInstance();
};

class GameMode {};
class GameModeCutscene : public GameMode {
public:
    void ClearSubtitle(ECBase::ECString* text);
};

class GameModeController {
public:
    int GetGameMode();
    __forceinline void ClearCutsceneSubtitle(LocString& line) {
        if (GetGameMode() == 5) {
            GameModeCutscene* cutscene = static_cast<GameModeCutscene*>(modes[5]);
            cutscene->ClearSubtitle(static_cast<ECBase::ECString*>(line.GetText()));
        }
    }
    char pad0[0x58];
    GameMode** modes;
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};
extern CClientExoApp* g_clientExoApp;

namespace FacialAnimation {
class FacialAnimationManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual bool UnloadAnimSet(std::wstring* p);
    static FacialAnimationManager* Get();
};
}

namespace EC {
namespace Cutscene {
class Actor::ActionSpeakLine : public Action {
public:
    virtual ~ActionSpeakLine();
    virtual void Update(float dt, float tLocal);
    virtual void Stop();
    virtual void SetPaused(bool paused);
    virtual void vf18();
    std::wstring unk28;
    std::wstring unk44;
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char pad63;
    SoundEventInstance* unk64;
    char pad68[8];
    LocString unk70;
};
}
}

// FUNCTION: 0x007D9760
EC::Cutscene::Actor::ActionSpeakLine::~ActionSpeakLine()
{
    FacialAnimation::FacialAnimationPlayer* fap = actor->GetFacialAnimationPlayer();
    if (fap != 0) {
        fap->StopAnimation(false, actor->player->playedThrough == false);
        if (actor->player->skipped != false) {
            fap->CancelFadeOut();
        }
    }
    if (unk64 != 0) {
        if (actor->player->skipped == false) {
            unk64->PinProject(true);
            unk64 = 0;
        }
        else {
            unk64->FreeEvent();
            SoundEventInstance* s = unk64;
            if (s != 0) {
                delete s;
                unk64 = 0;
            }
        }
    }
    FacialAnimation::FacialAnimationManager* mgr = FacialAnimation::FacialAnimationManager::Get();
    mgr->UnloadAnimSet(&unk28);
    if (actor->player->state == 3 && g_clientExoApp != 0) {
        GameModeController* gmc = g_clientExoApp->gameModeController;
        gmc->ClearCutsceneSubtitle(unk70);
    }
    unk61 = 0;
    unk60 = 0;
}
