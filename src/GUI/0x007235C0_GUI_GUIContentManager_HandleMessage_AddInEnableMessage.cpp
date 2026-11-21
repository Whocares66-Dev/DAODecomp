#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t buf[8];
    int pad0;
    unsigned size;
    int pad1;
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& o);
    void append(const void* s);
};
}

namespace ECBase {
class ECString {
public:
    int pad0[7];
    void Assign(const wchar_t* s);
};
}

class LocString {
public:
    int pad0[10];
    void* SetStringId(unsigned int stringId);
};

class PopupData {
public:
    PopupData();
    ~PopupData();
    LocString first;
    LocString second;
    LocString third[3];
    ECBase::ECString ec;
    std::wstring dst[3];
    unsigned char flag;
    int pad[10];
};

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
    void EnableAddIn(void* p, bool cascade, bool quiet);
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

class AddInEnableMessage {
public:
    int pad0;
    unsigned int contentIndex;
};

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
    bool HandleMessage_AddInEnableMessage(const AddInEnableMessage& msg);
};
}

// FUNCTION: 0x007235C0
bool GUI::GUIContentManager::HandleMessage_AddInEnableMessage(const AddInEnableMessage& msg)
{
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* of = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager* cm = of->contentManager;
        if (cm != 0) {
            unsigned int id = ((GUIContentManager*)cm)->ContentIdAt(msg.contentIndex);
            if (id != 0) {
                if (Stub::GetEclipseGame() != 0) {
                    if (Stub::GetEclipseGame()->GetAddInManager()->HasPrerequisites(((Stub*)(id + 0xd0))->GetAddress_0xC())) {
                        PopupData popup;
                        std::wstring tmp(L"PRCContentManager.GUIPRCDialogResult 1 ");
                        tmp.append((const void*)msg.contentIndex);
                        popup.first.SetStringId(0x590bc);
                        popup.flag = 0;
                        popup.second.SetStringId(0x4f76c);
                        popup.ec.Assign(L"PRCContentManager.GUIPRCDialogResult");
                        popup.third[0].SetStringId(0x590bd);
                        popup.dst[0] = tmp;
                        GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
                        if (gui != 0) {
                            gui->ShowPopup(&popup);
                        }
                        return true;
                    }
                }
                Stub::GetEclipseGame()->GetAddInManager()->EnableAddIn(((Stub*)(id + 0xf8))->GetAddress_0xC(), true, false);
                Stub::GetEclipseGame()->GetAddInManager()->MarkAddInsXmlDirty();
                refresher.RefreshData();
                cm->MarkStatusDirty();
            }
        }
    }
    return true;
}

