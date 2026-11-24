#include <intrin.h>
class OnlineFeatures;
class AddInRecord;
namespace ECBase { template<class T> class ECDynArray; }

// Supply the caller-visible members omitted by the partial declarations.
#define find(c, pos) find(c, pos); wstring(const wchar_t* text)
#define Get() Get(); OnlineFeatures* GetOnlineFeatures(); ECBase::ECDynArray<AddInRecord>* GetAddInManager(); char padCC[0x1bc - 0xcc]; int unk1bc; char pad1C0[0x20]; bool unk1e0
#pragma push_macro("_Tidy")
#define _Tidy() push_back(const T& value); void _Tidy() __pragma(pop_macro("_Tidy"))
#include "Legacy/AddInRecordStandIns.h"
#undef Get
#undef find

namespace ECBase {
template<> class ECDynArray<AddInRecord> {
public:
    unsigned GetCount();
    AddInRecord* At(unsigned);
    void* operator=(void* other);
};
}

template<> std::vector<std::wstring>::~vector();

class DirectoryName {
    unsigned storage[sizeof(std::wstring) / sizeof(unsigned)];
public:
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(storage); }
    __forceinline DirectoryName(const wchar_t* text) { value().wstring::wstring(text); }
    __forceinline ~DirectoryName() { value().~wstring(); }
};

namespace ECBase {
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



class ModuleInfoList {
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
};

class GameModeController {
public:
    char pad0[0x78];
    int currentMode;
};

class CClientExoApp {
public:
    char pad0[0x58];
    ModuleInfoList field58;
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
                DirectoryName s1(L"WRITE_OVERRIDE:");
                names.push_back(s1.value());
            }
            {
                DirectoryName s2(L"WRITE_DATA:");
                names.push_back(s2.value());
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
                        static_cast<ECBase::ECDynArrayPtr*>(reinterpret_cast<Stub&>(g_clientExoApp->field58).GetAddress_0xC())->DeleteAll(false);
                        CClientExoApp* app = g_clientExoApp;
                        app->RefreshModuleInfoList(reinterpret_cast<Stub&>(app->field58).GetAddress_0xC());
                        g_clientExoApp->field58.vf24();
                    }
                }
            }
        }
    }
    unk162 = false;
}



