namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SellItemMessage : public Messages::Message {
public:
    SellItemMessage() : Messages::Message() {
        creatureId = 0;
        itemId = 0;
        count = 0;
    }
    static void* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    unsigned int creatureId;
    unsigned int itemId;
    int count;
};

// FUNCTION: 0x007EAFE0
void* SellItemMessage::Create()
{
    return new SellItemMessage();
}
