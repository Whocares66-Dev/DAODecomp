#pragma once
#include "Messages/Message.h"

class RetrieveAchievementInfoMessage : public Messages::Message
{
  public:
    RetrieveAchievementInfoMessage() : Messages::Message()
    {
        unk4 = 0;
    }
    RetrieveAchievementInfoMessage(const RetrieveAchievementInfoMessage &other) : Messages::Message(other)
    {
        unk4 = other.unk4;
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static void *Create();
    int unk4;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
