// Candidate for 0x005D4910 GUIDialogResultMessage::InitType.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class GUIDialogResultMessage : public Messages::Message {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
};

// FUNCTION: 0x005D4910
void * GUIDialogResultMessage::InitType()
{
    if ((GUIDialogResultMessage::GetType::s_guard & 1) == 0) {
        GUIDialogResultMessage::GetType::s_guard = GUIDialogResultMessage::GetType::s_guard | 1;
        GUIDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return (void*)1;
}
