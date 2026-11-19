// Candidate for 0x00733B00 CharGenSelectLevelupClassMessage::Create.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class CharGenSelectLevelupClassMessage : public Messages::GameMessage {
public:
    CharGenSelectLevelupClassMessage() : Messages::GameMessage() {
        unk4 = 0;
        unk8 = 0;
    }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();

    int unk4;
    int unk8;
};

// FUNCTION: 0x00733B00
void* CharGenSelectLevelupClassMessage::Create()
{
    CharGenSelectLevelupClassMessage* p = new CharGenSelectLevelupClassMessage();
    return p;
}
