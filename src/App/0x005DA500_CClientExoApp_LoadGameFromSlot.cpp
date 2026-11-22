#include <windows.h>

namespace std {
class wstring {
public:
    char pad0[20];
    int size;
    int pad1;
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    int pad[7];
    void Assign(const wchar_t* s);
};
}

class LocString {
public:
    int pad[10];
    void SetStringId(unsigned int id);
};

class PopupData {
public:
    LocString text;
    LocString b;
    int pad1[(0xcc - 0x54) / 4];
    ECBase::ECString ecCC;
    char pad2[0x13c - 0xe8];
    bool flag13c;
    char pad3[0x168 - 0x13d];
    PopupData();
    ~PopupData();
};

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
    std::wstring GetCampaignResource();
    bool LoadFromSlot(std::wstring* character, unsigned int slot, unsigned int kind);
};

class CClientExoApp {
public:
    char pad0[0x14c];
    SaveGame* saveGame;
    char pad1[0x158 - 0x150];
    GUI::DragonAgeGUISystem* guiSystem;
    char pad2[0x218 - 0x15c];
    ECBase::ECString str218;
    std::wstring str234;
    unsigned int field250;
    unsigned int field254;
    int LoadModule(std::wstring name, unsigned int a8);
    bool LoadGameFromSlot(std::wstring* path, unsigned int a2, unsigned int a3);
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x005DA500
bool CClientExoApp::LoadGameFromSlot(std::wstring* path, unsigned int a2, unsigned int a3)
{
    std::wstring slot;
    SaveGame* pSave = new SaveGame();
    if (pSave->LoadFromSlot(path, a2, a3) == 1) {
        slot = pSave->GetCampaignResource();
    }
    if (slot.size != 0) {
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
        popup.text.SetStringId(0x5b697);
        popup.flag13c = false;
        popup.b.SetStringId(0x4f76b);
        popup.ecCC.Assign(L"GUI.DialogBoxClosed");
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

