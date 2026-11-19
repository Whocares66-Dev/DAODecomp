// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4 = 0 bytes + 1 reference problem). Code: base Messages::Message ctor, vftable store, member std::wstring name at +4 (stand-in class with ctor/dtor, int pad[6]), empty body. Only remaining flag is an aux vtable reference: ??_7AddInDetailsMessage@@6B@+0x18 points to 0x006092D0, which the address library names GUI::GoToCodexMessage::Read; the checker wants that name there. Declaring Read_UInt or not made no difference. NAME: 0x006092D0 library name for the vtable entry at AddInDetailsMessage vftable+0x18 looks questionable (slot 6 is GetName 0x723250 per skeleton); keeper should check the vtable slot listing.
// Candidate for 0x007228A0 AddInDetailsMessage::AddInDetailsMessage.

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
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x007228A0
AddInDetailsMessage::AddInDetailsMessage()
{
}
