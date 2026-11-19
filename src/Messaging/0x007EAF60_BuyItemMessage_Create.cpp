// Candidate for 0x007EAF60 BuyItemMessage::Create.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class BuyItemMessage : public Messages::Message {
public:
    BuyItemMessage() {
        creatureId = 0;
        itemId = 0;
        count = 0;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static void* Create();
    unsigned int creatureId;
    unsigned int itemId;
    int count;
};

// FUNCTION: 0x007EAF60
void* BuyItemMessage::Create()
{
    return new BuyItemMessage();
}
