#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class EquipmentChangedMessage : public Messages::Message
{
  public:
    virtual Messages::ClassInfo *GetType() const; // override slot 0, matched, 0x007B1E10
    virtual void *Clone();   // override slot 1, matched, 0x007B1E40
    virtual void InitType(); // override slot 2, matched, 0x007B1EB0
    virtual void *GetName(); // new slot 6, matched, 0x007B1ED0
    static Messages::ClassInfo s_classInfo;
    EquipmentChangedMessage()
    {
    }
    EquipmentChangedMessage(const EquipmentChangedMessage &other) : Messages::Message(other)
    {
    }
    struct GetType
    {
        static unsigned int s_guard;
    };
};
