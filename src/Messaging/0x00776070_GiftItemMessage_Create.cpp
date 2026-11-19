// Candidate for 0x00776070 GiftItemMessage::Create.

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
}

class GiftItemMessage : public Messages::Message {
public:
    GiftItemMessage() : Messages::Message(), field4(0), field8(0) {}
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();

    static void* Create();

    int field4;
    int field8;
};

// FUNCTION: 0x00776070
void* GiftItemMessage::Create()
{
    return new GiftItemMessage();
}
