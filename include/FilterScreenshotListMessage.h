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
    static int s_instanceCount;
};
}
class FilterScreenshotListMessage : public Messages::Message {
public:
    FilterScreenshotListMessage() : unk4(0) {}
    FilterScreenshotListMessage(const FilterScreenshotListMessage& other)
        : Messages::Message(other), unk4(other.unk4) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static void* Create();
    int unk4;
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
