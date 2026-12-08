#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
class RimLoadedMessage : public Messages::GameMessage
{
  public:
    RimLoadedMessage();
    RimLoadedMessage(const ECBase::ECString &name);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    ECBase::ECString rimName;
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
