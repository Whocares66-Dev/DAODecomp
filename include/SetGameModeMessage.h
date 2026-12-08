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
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    int gameMode;
};
