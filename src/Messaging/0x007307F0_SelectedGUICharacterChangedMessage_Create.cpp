// Candidate for 0x007307F0 SelectedGUICharacterChangedMessage::Create.

namespace Messages {
class Message {
public:
    Message();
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
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x007307F0
void* SelectedGUICharacterChangedMessage::Create()
{
    return new SelectedGUICharacterChangedMessage();
}
