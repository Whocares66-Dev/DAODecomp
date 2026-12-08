#pragma once
#include "Messages/GameMessage.h"
#include <windows.h>
namespace Messages { struct ClassInfo; }
class CharGenSelectClassMessage : public Messages::GameMessage
{
  public:
    CharGenSelectClassMessage();
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int creatureId;
    unsigned int previousClassId;
    unsigned int classId;
    unsigned int rebuildPaperdoll;
    static Messages::Message *Create();
};
