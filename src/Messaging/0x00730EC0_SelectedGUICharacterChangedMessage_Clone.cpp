// Candidate for 0x00730EC0 SelectedGUICharacterChangedMessage::Clone.

namespace Messages {
class Message {
public:
    Message() {}
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SelectedGUICharacterChangedMessage : public Messages::Message {
public:
    SelectedGUICharacterChangedMessage() {}
    SelectedGUICharacterChangedMessage(const SelectedGUICharacterChangedMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x00730EC0
void* SelectedGUICharacterChangedMessage::Clone()
{
    return new SelectedGUICharacterChangedMessage(*this);
}
