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
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

extern unsigned int DAT_00C1D264;
extern unsigned int DAT_00C37A9C;

class ShowFloatyMessage : public Messages::GameMessage {
public:
    ShowFloatyMessage() : Messages::GameMessage() {
        unk4 = 0;
    }
    ShowFloatyMessage(const ShowFloatyMessage& other) : Messages::GameMessage(other) {
        unk4 = other.unk4;
    }
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    int unk4;
};

// FUNCTION: 0x00775090
void* ShowFloatyMessage::InitType()
{
    if ((DAT_00C37A9C & 1) == 0) {
        DAT_00C37A9C = DAT_00C37A9C | 1;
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
