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

class AddInDisableMessage : public Messages::Message {
public:
    AddInDisableMessage() {
        unk4 = 0;
    }
    static void* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    int unk4;
};

// FUNCTION: 0x00722B90
void* AddInDisableMessage::Create()
{
    return new AddInDisableMessage();
}
