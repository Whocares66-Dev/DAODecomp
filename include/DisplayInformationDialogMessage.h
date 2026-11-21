#pragma once
#include <new>
struct ClassInfo { int unk0; ClassInfo* parent; };
namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}
class DisplayInformationDialogMessage : public Messages::Message {
public:
    DisplayInformationDialogMessage() : Messages::Message() { field4 = 0; }
    DisplayInformationDialogMessage(const DisplayInformationDialogMessage& other) : Messages::Message(other) { field4 = other.field4; }
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    static void* Create();
    int field4;
};
