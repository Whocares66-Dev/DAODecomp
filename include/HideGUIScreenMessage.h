#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }

class HideGUIScreenMessage : public Messages::GameMessage
{
  public:
    HideGUIScreenMessage();
    HideGUIScreenMessage(const ECBase::ECString &screenName);
    HideGUIScreenMessage(const HideGUIScreenMessage &other);
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create();
    ECBase::ECString screenNameStr;
};
