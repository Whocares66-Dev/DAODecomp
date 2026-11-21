#pragma once

namespace Messages {
class MessageReceiver {
public:
    MessageReceiver();
    MessageReceiver(const MessageReceiver& source);
    virtual int* GetClassInfo();
    virtual void* Clone() = 0;
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int CallInitMessageReceiver();
    static int s_classInfo;
    bool unk4;
};
}
