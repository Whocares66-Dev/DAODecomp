#pragma once
#include "Messages/GameMessage.h"
#include <new>
namespace Messages { struct ClassInfo; }
class CharGenUpdateBeardMessage : public Messages::GameMessage
{
  public:
    CharGenUpdateBeardMessage()
    {
        beardValue = 0;
    }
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
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::GameMessage::StaticClassInfo())
    static Messages::Message *Create();
};
