namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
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
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class AddInStatusMessage : public Messages::Message {
public:
    AddInStatusMessage();
    AddInStatusMessage(const AddInStatusMessage& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~AddInStatusMessage() {}
    virtual void * GetName();
    std::wstring name;
};

// FUNCTION: 0x00722A30
AddInStatusMessage::AddInStatusMessage(const AddInStatusMessage& other)
    : Messages::Message(other), name(other.name)
{
}
