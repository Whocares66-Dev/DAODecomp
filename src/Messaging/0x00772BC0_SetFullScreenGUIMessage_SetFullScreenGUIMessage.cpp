// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4 from one reference-name problem). Remaining issue: checker aux says my SetFullScreenGUIMessage::Read_UInt override sits at 0x006092D0, which the address library names GUI::GoToCodexMessage::Read, at ??_7 +0x18. Vtable slot order looks right by my reading (base Message: GetType, Clone, InitType, vf0C, ~, Read_UInt; new: GetName, vf1C, vf20, vf24, vf28), and reordering the declarations did not change the aux line. NAME: 0x006092D0 library name GUI::GoToCodexMessage::Read may be wrong for this slot, or the checker's +0x18 offset is off by one slot; the address library keeper should check.
// Candidate for 0x00772BC0 SetFullScreenGUIMessage::SetFullScreenGUIMessage.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class SetFullScreenGUIMessage : public Messages::Message {
public:
    SetFullScreenGUIMessage();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~SetFullScreenGUIMessage();
    virtual void Read_UInt(void* stream);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring name;
};

// FUNCTION: 0x00772BC0
SetFullScreenGUIMessage::SetFullScreenGUIMessage()
{
}
