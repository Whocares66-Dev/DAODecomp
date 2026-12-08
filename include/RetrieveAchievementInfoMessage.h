#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class RetrieveAchievementInfoMessage : public Messages::Message
{
  public:
    RetrieveAchievementInfoMessage() : Messages::Message()
    {
        achievementIndex = 0;
    }
    RetrieveAchievementInfoMessage(const RetrieveAchievementInfoMessage &other) : Messages::Message(other)
    {
        achievementIndex = other.achievementIndex;
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    int achievementIndex;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
