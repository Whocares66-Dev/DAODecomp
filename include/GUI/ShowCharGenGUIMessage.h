#pragma once

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;

};
}

namespace Messages {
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
class ShowCharGenGUIMessage : public Messages::Message {
public:
    virtual void* GetType();  // override slot 0, matched, 0x00608A90
    virtual void* Clone();  // override slot 1, matched, 0x00608AC0
    virtual void InitType();  // override slot 2, matched, 0x00608B30
    virtual void* GetName();  // new slot 6, matched, 0x00608B50
    ShowCharGenGUIMessage() : field4(0) {}
    virtual void Read_UInt(void* stream);
    struct GetType { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
    static Messages::Message* Create();
    int field4;  // +0x4 own, 2 files
};
}

