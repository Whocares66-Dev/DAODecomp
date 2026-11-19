namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
};
}

namespace GUI {
class DialogBoxClosedMessage : public Messages::Message {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
};
}

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class Stub {
public:
    void* GetAddress_0xC();
};

class AddInsManager {
public:
    void EnableAddIn(void* name, unsigned char recurse, unsigned char no_apply);
    void Disable(void* name, unsigned char cascade, unsigned char quiet);
    bool MarkAddInsXmlDirty();
};

class EclipseGame {
public:
    static EclipseGame* Get();
    static EclipseGame* GetInstance();
    void* GetOnlineFeatures();
    AddInsManager* GetAddInManager();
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
    unsigned int ContentIdAt(unsigned int index);
    bool HandleMessage_GUIPRCDialogResultMessage(int param_1);
    int pad0[7];                       // 0x00..0x1B
    GUI::ContentRefresher refresher;   // 0x1C
};
}

class OnlineFeatures {
public:
    char pad0[0x6d20];
    GUI::GUIContentManager* contentManager;
};

class ClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
};
extern ClientExoApp* g_clientExoApp;

// FUNCTION: 0x007239C0
bool GUI::GUIContentManager::HandleMessage_GUIPRCDialogResultMessage(int param_1)
{
    void* sys = g_clientExoApp->guiSystem;
    if (sys != 0) {
        GUI::DialogBoxClosedMessage msg;
        Messages::Send(&msg, sys);
    }
    unsigned int id = 0;
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* of = (OnlineFeatures*)EclipseGame::Get()->GetOnlineFeatures();
        if (of->contentManager != 0) {
            id = of->contentManager->ContentIdAt(*(unsigned int*)(param_1 + 8));
        }
    }
    int count = *(int*)(param_1 + 4);
    if (count > 0 && id != 0) {
        count = count - 1;
        if (count != 0) {
            count = count - 1;
            if (count == 0) {
                EclipseGame::GetInstance()->GetAddInManager()->Disable(((Stub*)(id + 0xd0))->GetAddress_0xC(), 1, (unsigned char)count);
            }
        } else {
            EclipseGame::GetInstance()->GetAddInManager()->EnableAddIn(((Stub*)(id + 0xd0))->GetAddress_0xC(), 1, 0);
        }
        EclipseGame::GetInstance()->GetAddInManager()->MarkAddInsXmlDirty();
        refresher.RefreshData();
    }
    return true;
}
