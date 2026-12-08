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
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::Message *Create();
    ECBase::ECString screenNameStr;
};
