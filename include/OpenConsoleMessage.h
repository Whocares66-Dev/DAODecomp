#pragma once
#include "Messages/GameMessage.h"
class OpenConsoleMessage : public Messages::GameMessage
{
  public:
    OpenConsoleMessage()
    {
    }
    OpenConsoleMessage(const OpenConsoleMessage &other) : Messages::GameMessage(other)
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
