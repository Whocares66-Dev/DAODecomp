namespace Messages {
    class Message {
    public:
        Message();
        virtual void* GetType();
        virtual void* Clone();
        virtual void InitType();
        virtual ~Message();
    };
}

class HideFullScreenGUIMessage : public Messages::Message {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
};

namespace GUI {
    class DragonAgeGUISystem {
    public:
        char pad0[0x1e4];
        bool HandleMessage_HideFullScreenGUIMessage(void* message);
        bool HandleMessage_HideCraftingGUIMessage(void* message);
    };
}

// FUNCTION: 0x0060B3C0
bool GUI::DragonAgeGUISystem::HandleMessage_HideCraftingGUIMessage(void* message)
{
    HideFullScreenGUIMessage local;
    HandleMessage_HideFullScreenGUIMessage(&local);
    return true;
}
