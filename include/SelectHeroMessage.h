#pragma once
#include "Messages/GameMessage.h"

class SelectHeroMessage : public Messages::GameMessage
{
  public:
    SelectHeroMessage()
    {
        heroIndex = 0;
    }
    SelectHeroMessage(const SelectHeroMessage &other) : Messages::GameMessage(other)
    {
        heroIndex = other.heroIndex;
    }
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static void *Create(void);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int heroIndex;
};
