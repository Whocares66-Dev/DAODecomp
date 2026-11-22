#define STDWSTRING_GS_BUFFER
#include <PopupData.h>

namespace ECBase {
class ECString {
public:
    ECString& operator=(const ECString&);
    ECString* Assign(const wchar_t* s);
    int pad[7];
};
}
class SaveGame {
public:
    SaveGame();
    ~SaveGame();
    int pad[14];
    unsigned char Read(std::wstring* path);
    std::wstring GetCampaignResource();
};
namespace GUI {
class DragonAgeGUISystem {
public:
    bool ShowPopup(void* data);
};
}
class CClientExoApp {
public:
    bool LoadGameFromFile(std::wstring* path);
    int LoadModule(std::wstring name, unsigned int a8);
    int pad0[0x14c / 4];
    SaveGame* saveGame;
    int pad1[(0x158 - 0x150) / 4];
    GUI::DragonAgeGUISystem* guiSystem;
    int pad2[(0x218 - 0x15c) / 4];
    ECBase::ECString str218;
    ECBase::ECString str234;
    unsigned int field250;
    unsigned int field254;
};
extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x005DA7B0
bool CClientExoApp::LoadGameFromFile(std::wstring* path)
{
    std::wstring* savedPath = path;
    std::wstring localName;
    SaveGame* newSave = new SaveGame;
    if (newSave->Read(savedPath) == 1) {
        localName = newSave->GetCampaignResource();
    }
    if (localName.size != 0) {
        SaveGame* oldSave = saveGame;
        saveGame = newSave;
        if (LoadModule(localName, 1) == 0) {
            SaveGame* cur = saveGame;
            delete cur;
            saveGame = oldSave;
            ((std::wstring*)&str218)->operator=(*savedPath);
            str234.Assign(L"");
            field250 = 0;
            field254 = 0;
            return false;
        }
        if (oldSave) delete oldSave;
    } else {
        if (newSave) delete newSave;
        PopupData popup;
        popup.first.SetStringId(0x5b697);
        *(unsigned char*)&popup.pad138 = 0;
        popup.locs28[0].SetStringId(0x4f76b);
        ((ECBase::ECString*)&popup.slots[0])->Assign(L"GUI.DialogBoxClosed");
        GUI::DragonAgeGUISystem* gs = g_clientExoApp->guiSystem;
        if (gs) gs->ShowPopup(&popup);
    }
    if (saveGame == 0) saveGame = new SaveGame;
    str218.Assign(L"");
    str234.Assign(L"");
    field250 = 0;
    field254 = 0;
    return false;
}
