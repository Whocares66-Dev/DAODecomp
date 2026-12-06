#pragma once
#include "NoWinClassMacros.h"
#include "Messages/ClassInfo.h"

namespace Messages
{
class MessageReceiver
{
  public:
    static ClassInfo *StaticClassInfo()
    {
        static ClassInfo s_classInfo = {-1, 0};
        return &s_classInfo;
    }
    MessageReceiver();
    MessageReceiver(const MessageReceiver &source);
    virtual ClassInfo *GetClassInfo();
    virtual MessageReceiver *Clone() = 0;
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    void CallInitMessageReceiver();
    bool enabled;
};
} // namespace Messages
