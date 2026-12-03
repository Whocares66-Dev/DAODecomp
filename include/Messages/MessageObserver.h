#pragma once
#include "NoWinClassMacros.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/ClassInfo.h"
namespace Messages
{
class MessageObserver : public MessageReceiver, public Observer
{
  public:
    static ClassInfo s_classInfo;
    MessageObserver();
    MessageObserver(const MessageObserver &source);
    virtual ClassInfo *GetClassInfo();
    virtual MessageObserver *Clone();
    virtual void RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void *message);
};
} // namespace Messages
