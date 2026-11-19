namespace std {
struct wstring {
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*stream);
};
class GameMessage : public Message {
public:
};
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
}

class ShowAbilityHeaderMessage : public Messages::GameMessage {
public:
    ShowAbilityHeaderMessage() {
        unk4 = 0;
        unk6 = 0;
    }
    static void* Create();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void*stream);
    static Messages::ClassInfo s_classInfo;
    unsigned short unk4;
    unsigned char unk6;
};

// FUNCTION: 0x00779990
void* ShowAbilityHeaderMessage::Create()
{
    return new ShowAbilityHeaderMessage();
}
