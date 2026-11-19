// Candidate for 0x006076F0 GUI::GoToLevelUpMessage::CreateDefault.

void* operator_new(unsigned int size);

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
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class GoToLevelUpMessage : public Messages::Message {
public:
    GoToLevelUpMessage() : Messages::Message() {
        unk4 = 0;
        unk8 = 0;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read(void* ar);
    static void* CreateDefault();
    int unk4;
    unsigned char unk8;
};
}

// FUNCTION: 0x006076F0
void* GUI::GoToLevelUpMessage::CreateDefault()
{
    return new GoToLevelUpMessage();
}
