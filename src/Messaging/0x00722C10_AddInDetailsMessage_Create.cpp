// Candidate for 0x00722C10 AddInDetailsMessage::Create.

namespace std {
class wstring {
public:
    wstring();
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
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    std::wstring name;
    int unk1C;
    static Messages::ClassInfo s_classInfo;
    static void * Create();
};

// FUNCTION: 0x00722C10
void * AddInDetailsMessage::Create()
{
    return new AddInDetailsMessage();
}
