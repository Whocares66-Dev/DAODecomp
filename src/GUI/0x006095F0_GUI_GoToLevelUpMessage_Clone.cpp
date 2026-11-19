// Candidate for 0x006095F0 GUI::GoToLevelUpMessage::Clone.

void* operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message(const Message& other);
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
    GoToLevelUpMessage(const GoToLevelUpMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
        unk8 = other.unk8;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read(void* ar);
    int unk4;
    unsigned char unk8;
};
}

// FUNCTION: 0x006095F0
void* GUI::GoToLevelUpMessage::Clone()
{
    return new GoToLevelUpMessage(*this);
}
