#pragma once
#include "MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/ClassInfo.h"

#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
namespace Messages {
class MessageObserver : public MessageReceiver, public Observer {
public:
    static ClassInfo s_classInfo;
    MessageObserver();
    MessageObserver(const MessageObserver& source);
    virtual ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

