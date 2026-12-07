#pragma once
#include "Messages/Message.h"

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
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static void *Create();
    int achievementIndex;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
