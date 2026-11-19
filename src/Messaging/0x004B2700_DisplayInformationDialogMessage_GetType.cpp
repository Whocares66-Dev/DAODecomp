// Candidate for 0x004B2700 DisplayInformationDialogMessage::GetType.

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class DisplayInformationDialogMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x004B2700
void * DisplayInformationDialogMessage::GetType()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        DisplayInformationDialogMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &DisplayInformationDialogMessage::s_classInfo;
}
