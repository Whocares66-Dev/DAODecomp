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
    virtual void* GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class UnequipItemMessage : public Messages::GameMessage {
public:
    UnequipItemMessage() : unk4(0) {}
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~UnequipItemMessage();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    int unk4;
};

extern unsigned int DAT_00C3554C;
extern unsigned int DAT_00C1D264;

// FUNCTION: 0x007738F0
void* UnequipItemMessage::InitType()
{
    if ((DAT_00C3554C & 1) == 0) {
        DAT_00C3554C = DAT_00C3554C | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((int)s_classInfo.name == -1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}
