#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    static ClassInfo s_classInfo;
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void vf14(void* stream);
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}
class SetGameModeMessage : public Messages::GameMessage {
public:
    struct GetType { static unsigned int s_guard; };
    SetGameModeMessage() : Messages::GameMessage() { unk4 = 0; }
    SetGameModeMessage(const SetGameModeMessage& o) : Messages::GameMessage(o) { unk4 = o.unk4; }
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void vf14(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    int unk4;
};
