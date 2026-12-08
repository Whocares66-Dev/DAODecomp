#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class CharGenStartAppearanceSceneMessage : public Messages::GameMessage
{
  public:
    CharGenStartAppearanceSceneMessage() : Messages::GameMessage()
    {
        initializeDefaultAppearance = 0;
        skipDefaultAppearance = 0;
    }
    static Messages::Message *Create(void);
    virtual Messages::ClassInfo *GetType() const;
    struct GetType
    {
        static int s_guard;
    };
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    unsigned int initializeDefaultAppearance;
    unsigned int skipDefaultAppearance;
};
