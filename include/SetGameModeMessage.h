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
    SetGameModeMessage(const SetGameModeMessage &o) : Messages::GameMessage(o)
    {
        gameMode = o.gameMode;
    }
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    int gameMode;
};
