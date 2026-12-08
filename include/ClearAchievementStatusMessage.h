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
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    int achievementIndex;
};
