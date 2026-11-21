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
    virtual void Read_UInt(void* stream);
    virtual ~Message();
    virtual void Read_Int(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}

class SelectHeroMessage : public Messages::GameMessage {
public:
    SelectHeroMessage() { unk4 = 0; }
    SelectHeroMessage(const SelectHeroMessage& other) : Messages::GameMessage(other) { unk4 = other.unk4; }
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static void* Create(void);
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    int unk4;
};
