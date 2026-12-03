#pragma once
#include "Messages/GameMessage.h"

class CharGenStartAppearanceSceneMessage : public Messages::GameMessage
{
  public:
    CharGenStartAppearanceSceneMessage() : Messages::GameMessage()
    {
        initializeDefaultAppearance = 0;
        skipDefaultAppearance = 0;
    }
    CharGenStartAppearanceSceneMessage(const CharGenStartAppearanceSceneMessage &other) : Messages::GameMessage(other)
    {
        initializeDefaultAppearance = other.initializeDefaultAppearance;
        skipDefaultAppearance = other.skipDefaultAppearance;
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
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    unsigned int initializeDefaultAppearance;
    unsigned int skipDefaultAppearance;
};
