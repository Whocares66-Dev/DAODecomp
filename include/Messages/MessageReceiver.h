#pragma once
#include "NoWinClassMacros.h"

namespace Messages
{
struct ClassInfo;

class MessageReceiver
{
  public:
    MessageReceiver();
    MessageReceiver(const MessageReceiver &source);
    virtual ClassInfo *GetClassInfo();
    virtual MessageReceiver *Clone() = 0;
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    void CallInitMessageReceiver();
    static ClassInfo s_classInfo;
    bool enabled;
};
} // namespace Messages
