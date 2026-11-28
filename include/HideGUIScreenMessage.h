#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"

class HideGUIScreenMessage : public Messages::GameMessage
{
  public:
    HideGUIScreenMessage();
    HideGUIScreenMessage(const ECBase::ECString &screenName);
    HideGUIScreenMessage(const HideGUIScreenMessage &other);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual ~HideGUIScreenMessage()
    {
    }
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create();
    ECBase::ECString screenNameStr;
};
