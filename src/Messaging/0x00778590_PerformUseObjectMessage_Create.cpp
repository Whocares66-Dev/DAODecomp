namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
};
}

void* operator_new(unsigned int size);

class PerformUseObjectMessage : public Messages::Message {
public:
    PerformUseObjectMessage() : Messages::Message() {
        field4 = 0;
        field8 = 0;
        fieldC = 0;
    }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int field4;
    int field8;
    int fieldC;
};

// FUNCTION: 0x00778590
void* PerformUseObjectMessage::Create()
{
    return new PerformUseObjectMessage();
}
