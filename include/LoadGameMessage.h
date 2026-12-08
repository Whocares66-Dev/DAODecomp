#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class LoadGameMessage : public Messages::GameMessage
{
  public:
    struct GetType
    {
        static unsigned int s_guard;
    };
    LoadGameMessage() : Messages::GameMessage()
    {
        slot = 0;
        saveKind = 0;
    }
    LoadGameMessage(const LoadGameMessage &other) : Messages::GameMessage(other)
    {
        slot = other.slot;
        saveKind = other.saveKind;
    }
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    int slot;
    int saveKind;
};
