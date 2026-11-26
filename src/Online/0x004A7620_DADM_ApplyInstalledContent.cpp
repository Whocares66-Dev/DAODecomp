#include "DADM.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "ContentManager.h"
#include "AddInsManager.h"
#include "ECResMan/ResMan.h"
#include "Stub.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace ECBase {
class ECDynArrayPtr {
public:
    void DeleteAll(bool freeStorage);
};
}

namespace GUI {
void __stdcall ShowDialogBoxOk(unsigned int param_1);
}

namespace ECResMan {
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

class DirectoryName {
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
public:
    __forceinline ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(storage); }
    __forceinline DirectoryName(const wchar_t* text) { value().ECString::ECString(text); }
    __forceinline ~DirectoryName() { value().~ECString(); }
};

template<>
std::vector<ECBase::ECString>::~vector();

// FUNCTION: 0x004A7620
void DADM::ApplyInstalledContent(bool apply, bool success)
{
    if (ECResMan::Manager() != 0 && ECResMan::Manager()->field0 > 0) {
        ECResMan::Manager()->field0--;
    }
    if (apply && EclipseGame::Get() != 0 && ECResMan::Manager() != 0) {
        OnlineFeatures* of = EclipseGame::Get()->GetOnlineFeatures();
        OfferManager* om = of->offerMgr;
        if (om != 0) {
            om->SnapshotAddInItems();
        }
        if (EclipseGame::Get() != 0 && EclipseGame::Get()->unk1BC == 0 && EclipseGame::Get()->unk1E0 == 0) {
            ECBase::ECDynArray<ECBase::ECString> names(0);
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
            if (!unk163 && EclipseGame::Get() != 0 && EclipseGame::Get() != 0) {
                AddInsManager* arr = EclipseGame::Get()->GetAddInManager();
                unsigned int index = 0;
                unsigned int count = arr->GetCount();
                if (count > 0) {
                    do {
                        AddInRecord* rec = static_cast<AddInRecord*>(arr->At(index));
                        if (rec->unk177 == false) {
                            OnlineFeatures* of2 = EclipseGame::Get()->GetOnlineFeatures();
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
            OnlineFeatures* of3 = EclipseGame::Get()->GetOnlineFeatures();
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



