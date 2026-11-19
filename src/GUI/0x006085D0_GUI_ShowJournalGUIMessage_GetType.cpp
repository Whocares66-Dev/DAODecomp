// Candidate for 0x006085D0 GUI::ShowJournalGUIMessage::GetType.

namespace Messages {
struct ClassInfo {
    int unk0;
    void* parent;
};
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

namespace GUI {
class ShowJournalGUIMessage : public Messages::Message {
public:
    virtual void * GetType();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
};
}

// FUNCTION: 0x006085D0
void * GUI::ShowJournalGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        GUI::ShowJournalGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::ShowJournalGUIMessage::s_classInfo;
}
