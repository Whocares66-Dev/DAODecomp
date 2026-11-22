#include <windows.h>
#include "ECBase/ECString.h"
#define STDWSTRING_H
#include "PopupData.h"
#include "AddInDisableMessage.h"

// Preserve the out-of-line string operations used by this caller.
namespace StringCalls { namespace std {
class wstring : public ::std::wstring {
public:
    wstring(const wchar_t*);
    ~wstring();
    void append(const void*);
    wstring& operator=(const wstring&);
};
} }
#pragma strict_gs_check(on)

class ContentManager {
public:
    void MarkStatusDirty();
};

class OnlineFeatures {
public:
    int pad0[0x1b48];
    ContentManager* contentManager;
};

class AddInsManager;

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
    AddInsManager* GetAddInManager();
};

class Stub {
public:
    void* GetAddress_0xC();
    static EclipseGame* GetEclipseGame();
};

class AddInsManager {
public:
    bool HasPrerequisites(void* p);
    void Disable(void* p, bool cascade, bool quiet);
    void MarkAddInsXmlDirty();
};

namespace GUI { class DragonAgeGUISystem {
public:
    bool ShowPopup(void* popupData);
}; }

class ClientExoApp {
public:
    int pad0[0x158 / 4];
    GUI::DragonAgeGUISystem* guiSystem;
};
extern ClientExoApp* g_clientExoApp;

namespace GUI {
class ContentRefresher {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void RefreshData();
};
}

namespace GUI {
class GUIContentManager {
public:
    virtual void OnNotified(void* attribute);
    int pad0[6];
    GUI::ContentRefresher refresher;
    unsigned int ContentIdAt(unsigned int index);
    bool HandleMessage_AddInDisableMessage(const AddInDisableMessage& msg);
};
}

// FUNCTION: 0x007237C0
bool GUI::GUIContentManager::HandleMessage_AddInDisableMessage(const AddInDisableMessage& msg)
{
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* of = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager* cm = of->contentManager;
        if (cm != 0) {
            unsigned int id = ((GUIContentManager*)cm)->ContentIdAt(msg.unk4);
            if (id != 0) {
                if (Stub::GetEclipseGame() != 0) {
                    if (Stub::GetEclipseGame()->GetAddInManager()->HasPrerequisites(((Stub*)(id + 0xd0))->GetAddress_0xC())) {
                        PopupData popup;
                        StringCalls::std::wstring tmp(L"PRCContentManager.GUIPRCDialogResult 2 ");
                        tmp.append((const void*)msg.unk4);
                        popup.first.SetStringId(0x590be);
                        *(unsigned char*)&popup.pad138 = 0;
                        popup.locs28[0].SetStringId(0x4f76c);
                        ((ECBase::ECString&)popup.slots[0]).Assign(L"PRCContentManager.GUIPRCDialogResult");
                        popup.locs28[1].SetStringId(0x590bd);
                        ((StringCalls::std::wstring&)popup.slots[1]) = tmp;
                        GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
                        if (gui != 0) {
                            gui->ShowPopup(&popup);
                        }
                        return true;
                    }
                }
                Stub::GetEclipseGame()->GetAddInManager()->Disable(((Stub*)(id + 0xf8))->GetAddress_0xC(), true, false);
                Stub::GetEclipseGame()->GetAddInManager()->MarkAddInsXmlDirty();
                refresher.RefreshData();
                cm->MarkStatusDirty();
            }
        }
    }
    return true;
}
