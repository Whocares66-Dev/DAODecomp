namespace Messages {
class Message {
public:
    Message();
    ~Message();
    virtual void* GetType();
};
}

namespace GUI {
class HideInventoryGUIMessage : public Messages::Message {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
};
}

namespace GUI {
class DragonAgeGUISystem {
public:
    int pad0[0x1f4 / 4];
    bool HandleMessage_HideInventoryGUIMessage(void* message);
    bool HandleMessage_HideContainerGUIMessage(void* message);
};
}

// FUNCTION: 0x006067C0
bool GUI::DragonAgeGUISystem::HandleMessage_HideContainerGUIMessage(void* message)
{
    GUI::HideInventoryGUIMessage msg;
    return HandleMessage_HideInventoryGUIMessage(&msg);
}
