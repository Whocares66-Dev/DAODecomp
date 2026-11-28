#pragma once
#include "Messages/GameMessage.h"

class UpdateHeroAppearanceMessage : public Messages::GameMessage
{
  public:
    UpdateHeroAppearanceMessage() : heroIndex(0), saveIndex(0), refreshSaveList(0)
    {
    }
    static void *Create();
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    struct GetType
    {
        static int s_guard;
    };
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static Messages::ClassInfo s_classInfo;
    int heroIndex;
    unsigned int saveIndex;
    unsigned int refreshSaveList;
};
