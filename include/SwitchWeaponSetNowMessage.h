#pragma once
#include "Messages/GameMessage.h"
class SwitchWeaponSetNowMessage : public Messages::GameMessage
{
  public:
    static void *__cdecl Create();
    SwitchWeaponSetNowMessage() : Messages::GameMessage()
    {
        field4 = 0;
    }
    SwitchWeaponSetNowMessage(const SwitchWeaponSetNowMessage &other) : Messages::GameMessage(other)
    {
        field4 = other.field4;
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~SwitchWeaponSetNowMessage()
    {
    }
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int field4;
};
