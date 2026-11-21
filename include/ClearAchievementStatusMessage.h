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
class ClearAchievementStatusMessage : public Messages::Message {
public:
    ClearAchievementStatusMessage() : Messages::Message() { unk4 = 0; }
    ClearAchievementStatusMessage(const ClearAchievementStatusMessage& other) : Messages::Message(other) { unk4 = other.unk4; }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    void* InitTypeX();
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    int unk4;
};
