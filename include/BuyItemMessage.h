#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}
class BuyItemMessage : public Messages::Message {
public:
    BuyItemMessage() { creatureId = 0; itemId = 0; count = 0; }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static void* Create();
    struct GetType { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
    unsigned int creatureId;
    unsigned int itemId;
    int count;
};

