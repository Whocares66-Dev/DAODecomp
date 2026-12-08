#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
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
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    void *InitTypeX();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int achievementIndex;
};
