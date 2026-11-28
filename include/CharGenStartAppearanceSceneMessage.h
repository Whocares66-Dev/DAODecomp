#pragma once
#include "Messages/GameMessage.h"

class CharGenStartAppearanceSceneMessage : public Messages::GameMessage
{
  public:
    CharGenStartAppearanceSceneMessage() : Messages::GameMessage()
    {
        field4 = 0;
        field8 = 0;
    }
    CharGenStartAppearanceSceneMessage(const CharGenStartAppearanceSceneMessage &other) : Messages::GameMessage(other)
    {
        field4 = other.field4;
        field8 = other.field8;
    }
    static void *Create(void);
    virtual void *GetType();
    struct GetType
    {
        static int s_guard;
    };
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    int field4;
    int field8;
};
