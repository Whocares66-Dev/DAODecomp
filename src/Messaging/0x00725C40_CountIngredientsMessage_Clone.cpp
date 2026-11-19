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

class CountIngredientsMessage : public Messages::Message {
public:
    CountIngredientsMessage() {}
    CountIngredientsMessage(const CountIngredientsMessage& other) : Messages::Message(other) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    static void* Create();
};

// FUNCTION: 0x00725C40
void* CountIngredientsMessage::Clone()
{
    return new CountIngredientsMessage(*this);
}
