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

class SetBackpackSortMessage : public Messages::Message {
public:
    SetBackpackSortMessage() : Messages::Message() {
        unk4 = 0;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static void* Create();
    unsigned int unk4;
};

// FUNCTION: 0x00730950
void* SetBackpackSortMessage::Create()
{
    return new SetBackpackSortMessage();
}
