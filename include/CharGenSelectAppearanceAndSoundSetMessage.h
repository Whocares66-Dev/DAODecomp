#pragma once
#include "ECBase/ECString.h"
#include "Messages/GameMessage.h"
#include <windows.h>

#include "VC8StringOperations.h"
namespace Messages { struct ClassInfo; }
class CharGenSelectAppearanceAndSoundSetMessage : public Messages::GameMessage
{
  public:
    CharGenSelectAppearanceAndSoundSetMessage();
    CharGenSelectAppearanceAndSoundSetMessage(const CharGenSelectAppearanceAndSoundSetMessage &other);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    unsigned int creatureId;
    unsigned int appearanceId;
    ECBase::ECString name;
    static Messages::ClassInfo s_classInfo;
    static Messages::Message *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
