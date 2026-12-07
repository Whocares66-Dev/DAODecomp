#pragma once
#include "Messages/Message.h"
class ClearAchievementStatusMessage : public Messages::Message
{
  public:
    ClearAchievementStatusMessage() : Messages::Message()
    {
        achievementIndex = 0;
    }
    ClearAchievementStatusMessage(const ClearAchievementStatusMessage &other) : Messages::Message(other)
    {
        achievementIndex = other.achievementIndex;
    }
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    void *InitTypeX();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int achievementIndex;
};
