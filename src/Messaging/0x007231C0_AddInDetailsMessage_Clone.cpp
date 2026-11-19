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
    AddInDetailsMessage();
    AddInDetailsMessage(const AddInDetailsMessage& other);
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    std::wstring name;
    int unk1C;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x007231C0
void * AddInDetailsMessage::Clone()
{
    return new AddInDetailsMessage(*this);
}
