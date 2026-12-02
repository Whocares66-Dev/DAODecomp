#pragma once
#include "Messages/GameMessage.h"
#include <windows.h>

#include "VC8StringOperations.h"
class CharGenSelectAppearanceAndSoundSetMessage : public Messages::GameMessage
{
  public:
    CharGenSelectAppearanceAndSoundSetMessage();
    CharGenSelectAppearanceAndSoundSetMessage(const CharGenSelectAppearanceAndSoundSetMessage &other);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    unsigned int creatureId;
    int field_0x8;
    std::wstring name;
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
