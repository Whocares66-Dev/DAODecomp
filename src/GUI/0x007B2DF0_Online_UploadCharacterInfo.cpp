// Candidate for 0x007B2DF0 Online::UploadCharacterInfo(bool silent).

namespace std {
class wstring {
public:
    int pad0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    };
    unsigned size;
    unsigned cap;
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    void operator=(const wstring& other);
    wstring operator+(const wchar_t* s);
    const wchar_t* c_str() const { return cap >= 8 ? ptr : buf; }
};
}

namespace ECBase {
class ECString {
public:
    int pad[7];
    void Assign(const wchar_t* s);
};
}

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    const std::wstring* Find(const std::wstring& name);
};
}

class LockerUploadRequest {
public:
    int unk0;
    int unk4;
    std::wstring name8;
    std::wstring name24;
    ECBase::ECString name40;
    int unk5C;
    int unk60;
    union {
        int unk64;
        struct {
            unsigned char unk64b0;
            unsigned char unk64b1;
            unsigned char unk66;
            unsigned char unk67;
        };
    };
    LockerUploadRequest();
    LockerUploadRequest(const LockerUploadRequest& other);
    ~LockerUploadRequest();
};

class OnlineFeatures {
public:
    int QueueLockerUpload(LockerUploadRequest req);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class LocString {
public:
    char pad[0x28];
    void* SetStringId(unsigned int stringId);
};

class PopupData {
public:
    LocString text;
    LocString b;
    char pad1[0xc8 - 0x50];
    ECBase::ECString ecCC;
    char pad2[0x138 - 0xe4];
    bool flag138;
    char pad3[0x164 - 0x139];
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
    char pad0[0x18];
    std::wstring characterFolderName;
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

std::wstring FUN_004C35F0(const wchar_t* a, const std::wstring& b);

namespace Online {

// FUNCTION: 0x007B2DF0
void UploadCharacterInfo(bool silent)
{
    SaveGame* pSVar1;
    if ((!silent || g_ClientOptions == 0 || g_ClientOptions->field_2E0.GetByte_0xC() != 0) &&
        (pSVar1 = g_clientExoApp->saveGame) != 0) {
        std::wstring folder(pSVar1->characterFolderName);
        LockerUploadRequest req1;
        req1.name8 = folder + L".xml";
        req1.name40.Assign(L"");
        req1.unk5C = 0x835;
        req1.unk60 = 2;
        {
            std::wstring players(L"PLAYERS");
            req1.name24 = FUN_004C35F0(ECFileAccess::Aliases::Get()->Find(players)->c_str(), folder);
        }
        req1.unk66 = silent;
        bool bVar7;
        bVar7 = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req1) >= 0;
        if (bVar7 == true) {
            {
                LockerUploadRequest req2;
                req2.name8 = folder;
                req2.name40.Assign(L"Character image");
                req2.unk5C = 0xce9;
                req2.unk60 = 3;
                {
                    std::wstring players(L"PLAYERS");
                    req2.name24 = FUN_004C35F0(ECFileAccess::Aliases::Get()->Find(players)->c_str(), folder);
                }
                req2.unk66 = silent;
                bVar7 = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req2) >= 0;
            }
            if (bVar7 == true) {
                LockerUploadRequest req3;
                req3.name8 = folder + L"_portrait";
                req3.name40.Assign(L"Character portrait");
                req3.unk5C = 0xce7;
                req3.unk60 = 4;
                {
                    std::wstring players(L"PLAYERS");
                    req3.name24 = FUN_004C35F0(ECFileAccess::Aliases::Get()->Find(players)->c_str(), folder);
                }
                req3.unk66 = silent;
                bVar7 = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req3) >= 0;
            }
        }
        if (!silent && !bVar7) {
            PopupData popup;
            popup.text.SetStringId(0x5cf9d);
            popup.flag138 = bVar7;
            popup.b.SetStringId(0x4f76b);
            popup.ecCC.Assign(L"GUI.DialogBoxClosed");
            GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
            if (gui != 0) {
                gui->ShowPopup(&popup);
            }
        }
    }
}

}
