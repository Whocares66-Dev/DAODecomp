namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
};
}

namespace GUI {
class ShowInventoryGUIMessage : public Messages::Message {
public:
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read(void* ar);
    virtual void * GetName();
    bool unk4;
    int unk8;
    bool unkC;
};
}

// FUNCTION: 0x00608350
void * GUI::ShowInventoryGUIMessage::Clone()
{
    return new GUI::ShowInventoryGUIMessage(*this);
}
