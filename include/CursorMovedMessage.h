#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class CursorMovedMessage : public Messages::GameMessage
{
  public:
    CursorMovedMessage()
    {
    }
    static Messages::Message *Create();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::GameMessage::StaticClassInfo())
};
