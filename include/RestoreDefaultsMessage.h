#pragma once
#include "Messages/GameMessage.h"
class RestoreDefaultsMessage : public Messages::GameMessage
{
  public:
    RestoreDefaultsMessage()
    {
        tabIndex = 0;
    }
    RestoreDefaultsMessage(const RestoreDefaultsMessage &other) : Messages::GameMessage(other)
    {
        tabIndex = other.tabIndex;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int tabIndex;
};
