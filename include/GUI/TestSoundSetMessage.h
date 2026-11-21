#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}
namespace GUI {
class TestSoundSetMessage : public Messages::Message {
public:
    TestSoundSetMessage() { unk4 = 0; }
    TestSoundSetMessage(const TestSoundSetMessage& other) : Messages::Message(other) { unk4 = other.unk4; }
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    static void* CreateDefault();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    int unk4;
};
}
