#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class UpdateGameMessage : public Messages::Message
{
  public:
    UpdateGameMessage()
    {
    }
    static void *Create();
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
