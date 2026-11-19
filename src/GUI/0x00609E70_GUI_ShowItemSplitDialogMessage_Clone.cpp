namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class ShowItemSplitDialogMessage : public Messages::Message {
public:
    ShowItemSplitDialogMessage(const ShowItemSplitDialogMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    static void* CreateDefault();
};
}

// FUNCTION: 0x00609E70
void* GUI::ShowItemSplitDialogMessage::Clone()
{
    return new GUI::ShowItemSplitDialogMessage(*this);
}
