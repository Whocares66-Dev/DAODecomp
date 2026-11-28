#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
class SaveGameMessage : public Messages::GameMessage
{
  public:
    SaveGameMessage();
    SaveGameMessage(const SaveGameMessage &);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int saveField4;
    int saveField8;
    ECBase::ECString name;
};
