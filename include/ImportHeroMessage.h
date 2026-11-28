#pragma once
#include "Messages/GameMessage.h"
class ImportHeroMessage : public Messages::GameMessage
{
  public:
    ImportHeroMessage() : heroIndex(0), saveIndex(0)
    {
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
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create();
    int heroIndex;
    unsigned int saveIndex;
};
