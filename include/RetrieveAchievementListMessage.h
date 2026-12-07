#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class RetrieveAchievementListMessage : public Messages::Message
{
  public:
    RetrieveAchievementListMessage()
    {
    }
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream)
    {
    }
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
