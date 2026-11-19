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
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
};
}

class CharGenEndMessage : public Messages::GameMessage {
public:
    CharGenEndMessage() {
        unk4 = 0;
        unk8 = 0;
        unkC = 0;
    }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~CharGenEndMessage() {}
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
    int unk8;
    int unkC;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x007FC630
void* CharGenEndMessage::Create()
{
    return new CharGenEndMessage();
}
