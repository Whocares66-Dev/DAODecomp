#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vfC();
    virtual ~Message() {}
    virtual void vf14(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}
class ShowAllGuiLabelsMessage : public Messages::GameMessage {
public:
    ShowAllGuiLabelsMessage() { unk4 = 0; }
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf14(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
