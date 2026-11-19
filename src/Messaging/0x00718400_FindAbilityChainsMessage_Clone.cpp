namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message(const Message& other);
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

// FUNCTION: 0x00718400
void* FindAbilityChainsMessage::Clone()
{
    return new FindAbilityChainsMessage(*this);
}
