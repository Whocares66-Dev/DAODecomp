// Candidate for 0x007FBD20 LoadSeededCharactersMessage::Clone.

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
}

class LoadSeededCharactersMessage : public Messages::Message {
public:
    LoadSeededCharactersMessage() {}
    LoadSeededCharactersMessage(const LoadSeededCharactersMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x007FBD20
void* LoadSeededCharactersMessage::Clone()
{
    return new LoadSeededCharactersMessage(*this);
}
