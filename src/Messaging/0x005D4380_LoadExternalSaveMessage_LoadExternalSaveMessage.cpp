// best attempt, score 8 (0 = match), Claude Haiku 5.5: Score 8, 0 bytes differ: the code matches exactly. Remaining 2 reference-name problems are vftable slots only: +0x14 is 0x007185D0, which the library names Messages::WStringMessage::`scalar deleting destructor` (skeleton says Read_UInt override of 0x007749C0); +0x18 is 0x006092D0, which the library names GUI::GoToCodexMessage::Read. NAME: 0x005D4380 vftable slots +0x14/+0x18 library names cannot be right for a LoadExternalSaveMessage virtual; the skeleton's slot list (GetName at +0x18) disagrees with the table, which has GetName at +0x1C (0x005D4F50). I used an unnamed vf18 at +0x18 and GetName at +0x1C; Read_UInt kept at +0x14. Class base is declared as Messages::Message (size 4 vptr only; wstring member at +4), not GameMessage as the skeleton says.
// Candidate for 0x005D4380 LoadExternalSaveMessage::LoadExternalSaveMessage.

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
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class LoadExternalSaveMessage : public Messages::Message {
public:
    LoadExternalSaveMessage();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~LoadExternalSaveMessage();
    virtual void Read_UInt(void* stream);
    virtual void vf18();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring name;
};

// FUNCTION: 0x005D4380
LoadExternalSaveMessage::LoadExternalSaveMessage() : Messages::Message()
{
}
