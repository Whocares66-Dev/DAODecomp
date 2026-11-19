namespace Messages {
class Message {
public:
    Message();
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
    ShowItemSplitDialogMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    static void* CreateDefault();
};
}

// FUNCTION: 0x006079C0
void* GUI::ShowItemSplitDialogMessage::CreateDefault()
{
    return new GUI::ShowItemSplitDialogMessage();
}
