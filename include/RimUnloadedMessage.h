#pragma once
#include "RimLoadedMessage.h"
namespace Messages { struct ClassInfo; }
class RimUnloadedMessage : public Messages::GameMessage
{
  public:
    static Messages::Message *Create();
    RimUnloadedMessage();
    RimUnloadedMessage(const ECBase::ECString &);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *);
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    ECBase::ECString name;
};
