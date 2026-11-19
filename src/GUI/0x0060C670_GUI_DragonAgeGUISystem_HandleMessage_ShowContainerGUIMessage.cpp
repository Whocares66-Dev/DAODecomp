namespace Messages {
class Message {
public:
    Message();
    ~Message();
    virtual void* GetType();
};
}

namespace GUI {
class ShowInventoryGUIMessage : public Messages::Message {
public:
    ShowInventoryGUIMessage(void* p, bool b) {
        unk4 = true;
        unk8 = p;
        unkC = b;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    bool unk4;
    void* unk8;
    bool unkC;
};
}

namespace GUI {
class DragonAgeGUISystem {
public:
    int pad0[0x1f4 / 4];
    bool HandleMessage_ShowInventoryGUIMessage(void* message);
    bool HandleMessage_ShowContainerGUIMessage(void* message);
};
}

struct ShowContainerGUIMessageData {
    int vf0;
    int unk4;
    bool unk8;
};

// FUNCTION: 0x0060C670
bool GUI::DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage(void* message)
{
    ShowContainerGUIMessageData* m = (ShowContainerGUIMessageData*)message;
    bool v8 = m->unk8;
    int v4 = m->unk4;
    GUI::ShowInventoryGUIMessage msg((void*)v4, v8);
    return HandleMessage_ShowInventoryGUIMessage(&msg);
}
