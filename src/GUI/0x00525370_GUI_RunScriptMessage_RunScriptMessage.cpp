// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4, 0 bytes differ. Only remaining issue is a NAME problem: vftable slot +0x18 of GUI::RunScriptMessage (0x006092d0) is named GUI::GoToCodexMessage::Read in the address library, while the class's own Read_UInt override is expected there. NAME: 0x00525370 library name for 0x006092d0 (GoToCodexMessage::Read) cannot be right as the RunScriptMessage vftable slot +0x18 entry; likely a folded/misnamed function or library mislabel. Candidate uses Messages::Message base, own overrides GetType/Clone/InitType/vf0C/dtor/Read_UInt.
// Candidate for 0x00525370 GUI::RunScriptMessage::RunScriptMessage.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wchar_t* buf;
    unsigned int len;
    unsigned int res;
};
}

namespace Messages {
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

namespace GUI {
class RunScriptMessage : public Messages::Message {
public:
    RunScriptMessage();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~RunScriptMessage();
    virtual void Read_UInt(void* stream);
    std::wstring scriptText;
};
}

// FUNCTION: 0x00525370
GUI::RunScriptMessage::RunScriptMessage()
{
}
