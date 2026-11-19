// Candidate for 0x00607360 HideCraftingGUIMessage::Create.

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
};
}

class HideCraftingGUIMessage : public Messages::Message {
public:
    HideCraftingGUIMessage() : Messages::Message() {}
    virtual void* GetType();
    static void* Create();
};

// FUNCTION: 0x00607360
void* HideCraftingGUIMessage::Create()
{
    return new HideCraftingGUIMessage();
}
