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
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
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
