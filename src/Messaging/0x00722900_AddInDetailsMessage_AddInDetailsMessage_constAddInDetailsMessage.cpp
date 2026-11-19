// Candidate for 0x00722900 AddInDetailsMessage::AddInDetailsMessage_copy.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[6];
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
    static int s_instanceCount;
};
}

class AddInDetailsMessage : public Messages::Message {
public:
    AddInDetailsMessage(const AddInDetailsMessage& other);
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    std::wstring name;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00722900
AddInDetailsMessage::AddInDetailsMessage(const AddInDetailsMessage& other)
    : Messages::Message(other), name(other.name)
{
}
