// Candidate for 0x007B2DF0 Online::UploadCharacterInfo(bool silent).

// Use the verified seven-word string layout with the original out-of-line entry points.
#define pad0 pad0[7]; wstring(const wchar_t*); wstring operator+(const wchar_t*); const wchar_t* c_str() const { return ((const unsigned*)this)[6] >= 8 ? *(const wchar_t* const*)((const char*)this + 4) : (const wchar_t*)((const char*)this + 4); } typedef int HeaderPaddingExtent
#include "LockerUploadRequest.h"
#undef pad0
#include "PopupData.h"
#define wstring NativeWideString
#include "ECBase/ECString.h"
#undef wstring

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    const ECBase::ECString* Find(const ECBase::ECString& name);
};
}

class OnlineFeatures {
public:
    int QueueLockerUpload(LockerUploadRequest req);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class PopupDataLocal : public PopupData { public: char buffer[0]; };

namespace GUI {
class DragonAgeGUISystem {
public:
    bool ShowPopup(void* popupData);
};
}

class SaveGame {
public:
    char pad0[0x18];
    ECBase::ECString characterFolderName;
};

class Stub {
public:
    char GetByte_0xC();
};

class CClientOptions {
public:
    char pad0[0x2e0];
    Stub field_2E0;
};

class CClientExoApp {
public:
    char pad0[0x14c];
    SaveGame* saveGame;
    char pad1[0x158 - 0x150];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientOptions* g_ClientOptions;
extern CClientExoApp* g_clientExoApp;

ECBase::ECString FUN_004C35F0(const wchar_t* a, const ECBase::ECString& b);

namespace Online {

// FUNCTION: 0x007B2DF0
void UploadCharacterInfo(bool silent)
{
    SaveGame* pSVar1;
    if ((!silent || g_ClientOptions == 0 || g_ClientOptions->field_2E0.GetByte_0xC() != 0) &&
        (pSVar1 = g_clientExoApp->saveGame) != 0) {
        ECBase::ECString folder(pSVar1->characterFolderName);
        LockerUploadRequest req1;
        req1.name8 = folder + L".xml";
        ((ECBase::ECString*)&req1.name40)->Assign(L"");
        req1.unk5C = 0x835;
        req1.unk60 = 2;
        {
            ECBase::ECString players(L"PLAYERS");
            req1.name24 = FUN_004C35F0(ECFileAccess::Aliases::Get()->Find(players)->c_str(), folder);
        }
        req1.unk66 = silent;
        bool bVar7;
        bVar7 = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req1) >= 0;
        if (bVar7 == true) {
            {
                LockerUploadRequest req2;
                req2.name8 = folder;
                ((ECBase::ECString*)&req2.name40)->Assign(L"Character image");
                req2.unk5C = 0xce9;
                req2.unk60 = 3;
                {
                    ECBase::ECString players(L"PLAYERS");
                    req2.name24 = FUN_004C35F0(ECFileAccess::Aliases::Get()->Find(players)->c_str(), folder);
                }
                req2.unk66 = silent;
                bVar7 = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req2) >= 0;
            }
            if (bVar7 == true) {
                LockerUploadRequest req3;
                req3.name8 = folder + L"_portrait";
                ((ECBase::ECString*)&req3.name40)->Assign(L"Character portrait");
                req3.unk5C = 0xce7;
                req3.unk60 = 4;
                {
                    ECBase::ECString players(L"PLAYERS");
                    req3.name24 = FUN_004C35F0(ECFileAccess::Aliases::Get()->Find(players)->c_str(), folder);
                }
                req3.unk66 = silent;
                bVar7 = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req3) >= 0;
            }
        }
        if (!silent && !bVar7) {
            PopupDataLocal popup;
            popup.first.SetStringId(0x5cf9d);
            *(unsigned char*)&popup.pad138 = bVar7;
            popup.locs28[0].SetStringId(0x4f76b);
            ((ECBase::ECString*)&popup.slots[0])->Assign(L"GUI.DialogBoxClosed");
            GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
            if (gui != 0) {
                gui->ShowPopup(&popup);
            }
        }
    }
}

}
