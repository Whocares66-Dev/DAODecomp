// Candidate for 0x0070C260 SetQuickslotMessage::Clone.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};
}

class SetQuickslotMessage : public Messages::Message {
public:
    SetQuickslotMessage();
    SetQuickslotMessage(const SetQuickslotMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~SetQuickslotMessage();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();

    int unk4;
    int unk8;
    int unkC;
    std::wstring text10;
    std::wstring text2C;
};

// FUNCTION: 0x0070C260
void* SetQuickslotMessage::Clone()
{
    return new SetQuickslotMessage(*this);
}
