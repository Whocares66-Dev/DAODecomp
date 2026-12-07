#pragma once
#include "Messages/GameMessage.h"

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
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
