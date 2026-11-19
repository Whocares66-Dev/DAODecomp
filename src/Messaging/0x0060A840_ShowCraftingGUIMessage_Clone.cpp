// Candidate for 0x0060A840 ShowCraftingGUIMessage::Clone.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class ShowCraftingGUIMessage : public Messages::GameMessage {
public:
    ShowCraftingGUIMessage(const ShowCraftingGUIMessage& other) : Messages::GameMessage(other) {
        unk4 = other.unk4;
    }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~ShowCraftingGUIMessage();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    int unk4;
};

// FUNCTION: 0x0060A840
void* ShowCraftingGUIMessage::Clone()
{
    ShowCraftingGUIMessage* p = new ShowCraftingGUIMessage(*this);
    return p;
}
