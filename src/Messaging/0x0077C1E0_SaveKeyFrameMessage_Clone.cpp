namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class SaveKeyFrameMessage : public Messages::GameMessage {
public:
    SaveKeyFrameMessage(const SaveKeyFrameMessage& other) : Messages::GameMessage(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static SaveKeyFrameMessage * Create();
};

void* operator_new(unsigned int size);

// FUNCTION: 0x0077C1E0
void* SaveKeyFrameMessage::Clone()
{
    return new SaveKeyFrameMessage(*this);
}
