#include <windows.h>
// ECString uses the VC8 basic_string specialization. PopupData uses the
// shared out-of-line wstring declaration for the same ABI.
#define wstring vc8_wstring
#include "ECBase/ECString.h"
#undef wstring
#include "PopupData.h"

namespace GUI {
class DragonAgeGUISystem {
public:
    bool ShowPopup(void* popupData);
};
}

class SaveGame {
public:
    char pad[0x38];
    SaveGame();
    ~SaveGame();
    ECBase::ECString GetCampaignResource();
    bool LoadFromSlot(ECBase::ECString* character, unsigned int slot, unsigned int kind);
};

class CClientExoApp {
public:
    char pad0[0x14c];
    SaveGame* saveGame;
    char pad1[0x158 - 0x150];
    GUI::DragonAgeGUISystem* guiSystem;
    char pad2[0x218 - 0x15c];
    ECBase::ECString str218;
    ECBase::ECString str234;
    unsigned int field250;
    unsigned int field254;
    int LoadModule(ECBase::ECString name, unsigned int a8);
    bool LoadGameFromSlot(ECBase::ECString* path, unsigned int a2, unsigned int a3);
};

extern CClientExoApp* g_clientExoApp;

#pragma strict_gs_check(on)
// FUNCTION: 0x005DA500
bool CClientExoApp::LoadGameFromSlot(ECBase::ECString* path, unsigned int a2, unsigned int a3)
{
    ECBase::ECString slot;
    SaveGame* pSave = new SaveGame();
    if (pSave->LoadFromSlot(path, a2, a3) == 1) {
        slot = pSave->GetCampaignResource();
    }
    if (slot.size() != 0) {
        SaveGame* oldSave = this->saveGame;
        this->saveGame = pSave;
        if (LoadModule(slot, 1) == 0) {
            if (this->saveGame) {
                delete this->saveGame;
            }
            this->saveGame = oldSave;
            this->str218.Assign(L"");
            this->str234 = *path;
            this->field250 = a2;
            this->field254 = a3;
            return false;
        }
        if (oldSave) {
            delete oldSave;
        }
    } else {
        if (pSave) {
            delete pSave;
        }
        PopupData popup;
        popup.first.SetStringId(0x5b697);
        *(unsigned char*)&popup.pad138 = false;
        popup.locs28[0].SetStringId(0x4f76b);
        ((ECBase::ECString&)popup.slots[0]).Assign(L"GUI.DialogBoxClosed");
        GUI::DragonAgeGUISystem* gs = g_clientExoApp->guiSystem;
        if (gs != 0) {
            gs->ShowPopup(&popup);
        }
    }
    if (this->saveGame == 0) {
        this->saveGame = new SaveGame();
    }
    this->str218.Assign(L"");
    ((ECBase::ECString*)&this->str234)->Assign(L"");
    this->field250 = 0;
    this->field254 = 0;
    return false;
}
