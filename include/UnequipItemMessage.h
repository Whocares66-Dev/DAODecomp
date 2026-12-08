#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
class UnequipItemMessage : public Messages::GameMessage
{
  public:
    UnequipItemMessage() : itemId(0)
    {
    }
    static Messages::Message *Create();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf20(int, int);
    virtual void vf24(int, int, int, int);
    virtual void vf28(int, int);
    virtual void vf2C(int);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int itemId;
};
