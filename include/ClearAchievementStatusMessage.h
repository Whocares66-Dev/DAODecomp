#pragma once
#include "Messages/Message.h"
class ClearAchievementStatusMessage : public Messages::Message
{
  public:
    ClearAchievementStatusMessage() : Messages::Message()
    {
        unk4 = 0;
    }
    ClearAchievementStatusMessage(const ClearAchievementStatusMessage &other) : Messages::Message(other)
    {
        unk4 = other.unk4;
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    void *InitTypeX();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int unk4;
};
