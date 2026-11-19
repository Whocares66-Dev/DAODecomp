// Candidate for 0x007FBC10 LoadSeededCharactersMessage::Create.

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

class LoadSeededCharactersMessage : public Messages::Message {
public:
    LoadSeededCharactersMessage() {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x007FBC10
void* LoadSeededCharactersMessage::Create()
{
    return new LoadSeededCharactersMessage();
}
