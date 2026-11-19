// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4): all 86 bytes match. Only remaining issue is a vtable reference: the aux check says the vftable entry at +0x18 (AddInStatusMessage::vftable) points to 0x006092D0, which the library names GUI::GoToCodexMessage::Read, not Read_UInt. Tried: slot order variants (GetName before/after Read_UInt, vf10 vs inline ~AddInStatusMessage() {}, dropping Message's virtual dtor which loses the EH frame). Current candidate drops Read_UInt from the derived class and keeps GetName, which puts the name Read_UInt at +0x18 in the check; the skeleton's slot numbers may be off by one for the base (Message stand-in layout). NAME: 0x006092D0 library name GUI::GoToCodexMessage::Read may be wrong if it is the Message::Read_UInt override (0x007749C0 per skeleton) referenced from the vtable.
// Candidate for 0x007229D0 AddInStatusMessage::AddInStatusMessage. Check: python tools/daocheck.py <this file>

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
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~AddInStatusMessage() {}
    virtual void * GetName();
    std::wstring name;
};

// FUNCTION: 0x007229D0
AddInStatusMessage::AddInStatusMessage()
{
}
