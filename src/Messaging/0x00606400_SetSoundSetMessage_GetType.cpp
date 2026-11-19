namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    void operator=(const wstring& other);
};
}

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};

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
    static int s_instanceCount;
    static ClassInfo s_classInfo;
};

class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};
}

class SetSoundSetMessage : public Messages::GameMessage {
public:
    std::wstring name;  // +4
    int unk18[6];
    SetSoundSetMessage();
    SetSoundSetMessage(const SetSoundSetMessage& other);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~SetSoundSetMessage();
    virtual void Read_UInt(void* stream);
    virtual void vf2C();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00606400
void* SetSoundSetMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
