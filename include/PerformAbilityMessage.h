#pragma once

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt_UInt_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class PerformAbilityMessage : public Messages::GameMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt_UInt_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    PerformAbilityMessage() : unk4(0), unk8(0), unkC(0) {}
    static void* Create();
    int unk4;
    int unk8;
    int unkC;
};
