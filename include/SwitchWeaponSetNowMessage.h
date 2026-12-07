#pragma once
#include "Messages/GameMessage.h"
class SwitchWeaponSetNowMessage : public Messages::GameMessage
{
  public:
    static void *__cdecl Create();
    SwitchWeaponSetNowMessage() : Messages::GameMessage()
    {
        weaponSet = 0;
    }
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(Messages::DataStream *stream);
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
    unsigned int weaponSet;
};
