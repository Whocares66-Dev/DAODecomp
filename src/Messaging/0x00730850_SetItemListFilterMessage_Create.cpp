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

class SetItemListFilterMessage : public Messages::Message {
public:
    SetItemListFilterMessage() : Messages::Message() {
        unk4 = 0;
    }
    SetItemListFilterMessage(const SetItemListFilterMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
    }
    static void* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
};

// FUNCTION: 0x00730850
void* SetItemListFilterMessage::Create()
{
    return new SetItemListFilterMessage();
}
