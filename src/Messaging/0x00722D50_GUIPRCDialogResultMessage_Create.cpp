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

class GUIPRCDialogResultMessage : public Messages::Message {
public:
    GUIPRCDialogResultMessage() : Messages::Message() {
        unk4 = 0;
        unk8 = 0;
    }
    GUIPRCDialogResultMessage(const GUIPRCDialogResultMessage& other)
        : Messages::Message(other) {
        unk4 = other.unk4;
        unk8 = other.unk8;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);

    static void* Create();

    int unk4;
    int unk8;
};

// FUNCTION: 0x00722D50
void* GUIPRCDialogResultMessage::Create()
{
    return new GUIPRCDialogResultMessage();
}
