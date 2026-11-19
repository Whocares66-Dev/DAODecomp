namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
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
    virtual void* GetType();
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class CharGenSelectSpecializationMessage : public Messages::GameMessage {
public:
    CharGenSelectSpecializationMessage() : Messages::GameMessage() {
        unk4 = 0;
        unk8 = 0;
        unkC = 0;
    }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~CharGenSelectSpecializationMessage();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    int unk4;
    int unk8;
    int unkC;
};

// FUNCTION: 0x00735D10
void* CharGenSelectSpecializationMessage::Create()
{
    return new CharGenSelectSpecializationMessage();
}
