// Candidate for 0x005D4880 GUIDialogResultMessage::GUIDialogResultMessage. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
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
    GUIDialogResultMessage();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
    int unk4;
    std::wstring text;
};

// FUNCTION: 0x005D4880
GUIDialogResultMessage::GUIDialogResultMessage() : unk4(0)
{
}
