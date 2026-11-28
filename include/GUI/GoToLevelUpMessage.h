#pragma once
#include "Messages/Message.h"
namespace GUI
{
class GoToLevelUpMessage : public Messages::Message
{
  public:
    GoToLevelUpMessage() : Messages::Message()
    {
        creatureId = 0;
        preferControlledCreature = false;
    }
    GoToLevelUpMessage(const GoToLevelUpMessage &other) : Messages::Message(other)
    {
        creatureId = other.creatureId;
        preferControlledCreature = other.preferControlledCreature;
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *ar);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int creatureId;
    bool preferControlledCreature;
};
} // namespace GUI
