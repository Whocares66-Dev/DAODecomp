#pragma once
#include "Messages/GameMessage.h"

class HideFloatyMessage : public Messages::GameMessage
{
  public:
    HideFloatyMessage() : Messages::GameMessage()
    {
    }
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
