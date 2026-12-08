#pragma once
#include "Messages/GameMessage.h"

#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }

class EnableKeyRemappingMessage : public Messages::GameMessage
{
  public:
    EnableKeyRemappingMessage();
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    ECBase::ECString name;
    unsigned int bindingSlot;
    static Messages::Message *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
