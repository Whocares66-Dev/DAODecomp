namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class TestSoundSetMessage : public Messages::Message {
public:
    TestSoundSetMessage() { unk4 = 0; }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    int unk4;
    static void* CreateDefault();
};
}

// FUNCTION: 0x00607DA0
void* GUI::TestSoundSetMessage::CreateDefault()
{
    return new TestSoundSetMessage();
}
