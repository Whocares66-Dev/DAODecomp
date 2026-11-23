#pragma once

struct ClassInfoNode {
    void* unk0;
    const void* parent;
};

#include "VC8StringOperations.h"

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual ClassInfoNode* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static int s_instanceCount;
};
}

namespace GUI {
class SetCursorMessage : public Messages::Message {
public:
    SetCursorMessage();
    SetCursorMessage(const SetCursorMessage& other);
    virtual ClassInfoNode* GetType();
    virtual void* Clone();
    virtual void InitType();

    virtual void Read_UInt(void* stream);
    std::wstring text;
    static void* CreateDefault();
    static ClassInfoNode s_classInfo;
};
}
