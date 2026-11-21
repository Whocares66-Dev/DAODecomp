#pragma once

#include <windows.h>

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
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}
class GUIPRCDialogResultMessage : public Messages::Message {
public:
    virtual void* GetType();  // override slot 0, matched, 0x00723410
    virtual void* Clone();  // override slot 1, matched, 0x00723440
    virtual void* InitType();  // override slot 2, matched, 0x007234B0
    struct GetType { static unsigned int s_guard; };
    virtual void* GetName();  // new slot 6, matched, 0x007234D0
    GUIPRCDialogResultMessage() : Messages::Message() {
        unk4 = 0;
        unk8 = 0;
    }
    GUIPRCDialogResultMessage(const GUIPRCDialogResultMessage& other)
        : Messages::Message(other) {
        unk4 = other.unk4;
        unk8 = other.unk8;
    }
    virtual void Read_UInt(void* stream);
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    int unk4;  // +0x4 own, 2 files
    int unk8;  // +0x8 own, 2 files
};

