namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[4];
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class Archive {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void Serialize(void* data);
};

namespace GUI {
class GoToCodexMessage : public Messages::Message {
public:
    GoToCodexMessage();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~GoToCodexMessage();
    virtual void Read_UInt(void* ar);
    virtual void* GetName();
    std::wstring text;
    int unk14[3];
    void Read(void* ar);
};
}

// FUNCTION: 0x006092D0
void GUI::GoToCodexMessage::Read(void* ar)
{
    static_cast<Archive*>(ar)->Serialize(&text);
}
