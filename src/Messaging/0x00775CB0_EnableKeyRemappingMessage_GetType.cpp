namespace std {
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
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
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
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

class EnableKeyRemappingMessage : public Messages::GameMessage {
public:
    EnableKeyRemappingMessage();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~EnableKeyRemappingMessage();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    std::wstring name;
    int unk20;
};

// FUNCTION: 0x00775CB0
void * EnableKeyRemappingMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
