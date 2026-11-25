#include "SoundManager.h"
#include "CCModule.h"
#include "GameModeController.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h"
// Candidate for 0x005D6740 CClientExoApp::SetPaused.





class TutorialControl {
public:
    char pad0[0x88];
    int i88;
    char pad1[0x9c - 0x8c];
    int i9c;
    void RefreshPopup();
    void SendEvent(int type, class CScriptEvent* ev);
};




extern CClientExoApp* g_clientExoApp;
// the exe calls the import thunk 0x0041E870 directly (no dllimport)
extern "C" unsigned long __stdcall GetTickCount();

namespace {
// A temporary whose address is taken after the arguments are pushed (as with the original's reference binding): the
// derived constructor inlined, so the call uses the temporary's address, not the base constructor's return value.
struct PathTemp : ECBase::ECString {
    __forceinline PathTemp(const wchar_t* s) : ECBase::ECString(s) {}
};
}

// FUNCTION: 0x005D6740
void CClientExoApp::SetPaused(bool paused, bool param2)
{
    if (pausedFlag.Get() == paused) {
        return;
    }
    if (!paused) {
        CCModule* m = g_clientExoApp->GetModule();
        if (m != 0) {
            m = g_clientExoApp->GetModule();
            TutorialControl* tc = m->field_0x498;
            if (tc != 0 && tc->i88 != 0) {
                int ev = tc->i9c;
                if (ev != 0x42d || param2 == paused) {
                    tc->RefreshPopup();
                    return;
                }
                tc->SendEvent(0x42d, 0);
            }
        }
    }
    SetWorldClocksStopped(paused);
    gameModeController->OnPausedChanged(paused);
    if (paused) {
        GameModeController* controller = gameModeController;
        int mode = controller->currentMode;
        if (mode == 1 || mode == 0 || mode == 2 || mode == 4 || mode == 5) {
            { SoundManager::Get()->PlayOneShot(&PathTemp(L"audio_categories/ducking/OnGamePause"), 0, false, 0); }
        }
        if (mode == 3) {
            {SoundManager::Get()->SetCategoryPaused(L"VOambient", true); }
            {SoundManager::Get()->SetCategoryPaused(L"VOconversation", true); }
            {SoundManager::Get()->SetCategoryPaused(L"VOnarration", true); }
        }
    } else {
        { SoundManager::Get()->StopByPath(&PathTemp(L"audio_categories/ducking/OnGamePause")); }
        {SoundManager::Get()->SetCategoryPaused(L"VOambient", false); }
        {SoundManager::Get()->SetCategoryPaused(L"VOconversation", false); }
        {SoundManager::Get()->SetCategoryPaused(L"VOnarration", false); }
    }
    pausedFlag.Set(paused);
    secondPausedFlag.Set(param2);
    if (paused) {
        if (param2) pausedSince = GetTickCount();
    } else if (pausedSince != 0) {
        pausedTotal += GetTickCount() - pausedSince;
    }
}
