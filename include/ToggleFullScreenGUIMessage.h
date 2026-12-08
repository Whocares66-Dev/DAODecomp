#pragma once
#include "Messages/GameMessage.h"
#include "VC8StringOperations.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
class ToggleFullScreenGUIMessage : public Messages::GameMessage
{
  public:
    ToggleFullScreenGUIMessage();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void vf0C();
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
    static Messages::Message *Create();
    ECBase::ECString name; // +4: HandleMessage_ToggleFullScreenGUIMessage passes it to
                           // SceneIdByName (slot 12, const ECString&; 0x0060F2D4) and
                           // SetFullScreenGUIMessage(const ECString&) 0x00605DB0
};
