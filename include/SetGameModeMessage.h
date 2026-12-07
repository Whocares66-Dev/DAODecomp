#pragma once
#include "Messages/GameMessage.h"
class SetGameModeMessage : public Messages::GameMessage
{
  public:
    struct GetType
    {
        static unsigned int s_guard;
    };
    SetGameModeMessage() : Messages::GameMessage()
    {
        gameMode = 0;
    }
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(Messages::DataStream *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    int gameMode;
};
