#pragma once
#include "Messages/GameMessage.h"
#include <new>
namespace Messages { struct ClassInfo; }
class CharGenUpdateBeardMessage : public Messages::GameMessage
{
  public:
    CharGenUpdateBeardMessage();
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    float beardValue;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::Message *Create();
};
