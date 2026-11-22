#include <intrin.h>
// Candidate for 0x004A7620 DADM::ApplyInstalledContent.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int unk[7];
};

template<class T>
class vector {
public:
    explicit vector(unsigned int n);
    ~vector();
    void push_back(const T& v);
    int unk[4];
};
}

struct AddInRecord {
    char pad0[0x177];
    bool unk177;
};

namespace ECBase {
template<class T>
class ECDynArray {
public:
    unsigned int GetCount();
    void* At(unsigned int index);
};

class ECDynArrayPtr {
public:
    void DeleteAll(bool freeStorage);
};
}

class OfferManager {
public:
    void SnapshotAddInItems();
    char pad0[0x90];
    bool unk90;
};

class ContentManager {
public:
    void Refresh(char refresh_wallet, char refresh_content);
};

class OnlineFeatures {
public:
    char pad0[0x6d1c];
    OfferManager* offerMgr;
    ContentManager* contentManager;
    ContentManager* contentManager2;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
    ECBase::ECDynArray<AddInRecord>* GetAddInManager();
    char pad0[0x1bc];
    int unk1bc;
    char pad1[0x20];
    bool unk1e0;
};

EclipseGame* FUN_00401F30();

namespace GUI {
void __stdcall ShowDialogBoxOk(unsigned int param_1);
}

namespace ECResMan {
class ResMan {
public:
    std::vector<std::wstring>* RescanDirectorySources(std::vector<std::wstring>* names);
    int count;
};
ResMan* __cdecl Manager();
void __cdecl ReloadChangedResources(unsigned char flag);
}

class Stub {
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
    virtual void vf24();
    ECBase::ECDynArrayPtr* GetAddress_0xC();
};

class GameModeController {
public:
    char pad0[0x78];
    int currentMode;
};

class CClientExoApp {
public:
    char pad0[0x58];
    Stub field58;
    char pad1[0x114 - 0x5c];
    GameModeController* gameModeController;
    void RefreshModuleInfoList(void* moduleInfoList);
};

extern CClientExoApp* g_clientExoApp;

class DADM {
public:
    void ApplyInstalledContent(bool apply, bool success);
    char pad0[0x162];
    bool unk162;
    bool unk163;
};

// FUNCTION: 0x004A7620
void DADM::ApplyInstalledContent(bool apply, bool success)
{
    if (ECResMan::Manager() != 0 && ECResMan::Manager()->count > 0) {
        ECResMan::Manager()->count--;
    }
    if (apply && FUN_00401F30() != 0 && ECResMan::Manager() != 0) {
        OnlineFeatures* of = FUN_00401F30()->GetOnlineFeatures();
        OfferManager* om = of->offerMgr;
        if (om != 0) {
            om->SnapshotAddInItems();
        }
        if (EclipseGame::Get() != 0 && EclipseGame::Get()->unk1bc == 0 && EclipseGame::Get()->unk1e0 == 0) {
            std::vector<std::wstring> names(0);
            {
                std::wstring s1(L"WRITE_OVERRIDE:");
                names.push_back(s1);
            }
            {
                std::wstring s2(L"WRITE_DATA:");
                names.push_back(s2);
            }
            ECResMan::Manager()->RescanDirectorySources(&names);
            ECResMan::ReloadChangedResources(1);
        }
        if (success) {
            if (om != 0) {
                om->unk90 = true;
            }
        } else {
            if (!unk163 && FUN_00401F30() != 0 && EclipseGame::Get() != 0) {
                ECBase::ECDynArray<AddInRecord>* arr = EclipseGame::Get()->GetAddInManager();
                unsigned int index = 0;
                unsigned int count = arr->GetCount();
                if (count > 0) {
                    do {
                        AddInRecord* rec = (AddInRecord*)arr->At(index);
                        if (rec->unk177 == false) {
                            OnlineFeatures* of2 = FUN_00401F30()->GetOnlineFeatures();
                            ContentManager* t = of2->contentManager2;
                            _ReadWriteBarrier();
                            if (t != 0) {
                                typedef void (__thiscall *DialogCallback)(ContentManager*, unsigned int);
                                reinterpret_cast<DialogCallback>(&GUI::ShowDialogBoxOk)(t, 0x63591);
                                unk163 = true;
                            }
                            break;
                        }
                        index++;
                        count = arr->GetCount();
                    } while (index < count);
                }
            }
            OnlineFeatures* of3 = FUN_00401F30()->GetOnlineFeatures();
            if (of3->contentManager != 0) {
                of3->contentManager->Refresh(1, 1);
                if (g_clientExoApp != 0) {
                    GameModeController* gmc = g_clientExoApp->gameModeController;
                    if (gmc != 0 && gmc->currentMode == 8) {
                        g_clientExoApp->field58.GetAddress_0xC()->DeleteAll(false);
                        CClientExoApp* app = g_clientExoApp;
                        app->RefreshModuleInfoList(app->field58.GetAddress_0xC());
                        g_clientExoApp->field58.vf24();
                    }
                }
            }
        }
    }
    unk162 = false;
}



