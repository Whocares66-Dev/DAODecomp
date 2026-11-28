#pragma once
#include "Messages/GameMessage.h"
#include <windows.h>
class CharGenSelectClassMessage : public Messages::GameMessage
{
  public:
    CharGenSelectClassMessage();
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
    unsigned int creatureId;
    int unk8;
    int classId;
    int rebuildPaperdoll;
    static void *Create();
};
