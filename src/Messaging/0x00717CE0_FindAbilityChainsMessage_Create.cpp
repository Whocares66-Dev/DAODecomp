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
    virtual void Read(void* stream);
};
class GameMessage : public Message {
public:
};
}

class FindAbilityChainsMessage : public Messages::GameMessage {
public:
    FindAbilityChainsMessage() {
        FindAbilityChainsMessage_data = 0;
        unk8 = 0;
        unkC = 0;
    }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int FindAbilityChainsMessage_data;
    int unk8;
    int unkC;
};

// FUNCTION: 0x00717CE0
void* FindAbilityChainsMessage::Create()
{
    return new FindAbilityChainsMessage();
}
