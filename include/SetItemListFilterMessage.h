#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    static ClassInfo s_classInfo;
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}
class SetItemListFilterMessage : public Messages::Message {
public:
    struct GetType { static unsigned int s_guard; };
    typedef struct GetType GetTypeGuard;
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    SetItemListFilterMessage() : Messages::Message() { unk4 = 0; }
    SetItemListFilterMessage(const SetItemListFilterMessage& other) : Messages::Message(other) { unk4 = other.unk4; }
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    int unk4;
};
