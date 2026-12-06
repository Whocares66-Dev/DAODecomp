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
    static ClassInfo *StaticClassInfo()
    {
        static ClassInfo s_classInfo = {-1, 0};
        static ClassInfoLink link(&s_classInfo, MessageReceiver::StaticClassInfo());
        return &s_classInfo;
    }
    MessageObserver();
    MessageObserver(const MessageObserver &source);
    virtual ClassInfo *GetClassInfo();
    virtual MessageObserver *Clone();
    virtual void RegisterClass()
    {
        StaticClassInfo();
    }
    virtual ~MessageObserver();
    virtual void OnNotify(void *message);
};
} // namespace Messages
