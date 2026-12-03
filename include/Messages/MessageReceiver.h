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
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int CallInitMessageReceiver();
    static ClassInfo s_classInfo;
    bool enabled;
};
} // namespace Messages
