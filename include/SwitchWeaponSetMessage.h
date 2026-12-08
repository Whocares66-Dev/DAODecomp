#pragma once
#include "Messages/GameMessage.h"
#include <new>
namespace Messages { struct ClassInfo; }
class SwitchWeaponSetMessage : public Messages::GameMessage
{
  public:
    SwitchWeaponSetMessage() : Messages::GameMessage()
    {
        weaponSet = 0;
    }
    SwitchWeaponSetMessage(const SwitchWeaponSetMessage &other) : Messages::GameMessage(other)
    {
        weaponSet = other.weaponSet;
    }
    static Messages::Message *Create();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    unsigned int weaponSet;
};
