// Candidate for 0x0060A920 HideCraftingGUIMessage::Clone.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class HideCraftingGUIMessage : public Messages::GameMessage {
public:
    HideCraftingGUIMessage(const HideCraftingGUIMessage& other) : Messages::GameMessage(other) {}
    void* GetType();
    void* Clone();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0060A920
void* HideCraftingGUIMessage::Clone()
{
    return new HideCraftingGUIMessage(*this);
}
