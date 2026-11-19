// Candidate for 0x00777EC0 SelectHeroMessage::Create.

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    virtual ~Message();
    virtual void Read_Int(void* stream);
};
class GameMessage : public Message {
public:
};
}

class SelectHeroMessage : public Messages::GameMessage {
public:
    SelectHeroMessage() {
        unk4 = 0;
    }
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static void * Create(void);
    int unk4;
};

// FUNCTION: 0x00777EC0
void * SelectHeroMessage::Create(void)
{
    return new SelectHeroMessage();
}
