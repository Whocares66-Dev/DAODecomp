#pragma once
#include "Messages/GameMessage.h"
#include "VC8StringOperations.h"
#include "ECBase/ECString.h"
class ToggleFullScreenGUIMessage : public Messages::GameMessage
{
  public:
    ToggleFullScreenGUIMessage();
    ToggleFullScreenGUIMessage(const ToggleFullScreenGUIMessage &other);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~ToggleFullScreenGUIMessage()
    {
    }
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    ECBase::ECString name; // +4: HandleMessage_ToggleFullScreenGUIMessage passes it to
                           // SceneIdByName (slot 12, const ECString&; 0x0060F2D4) and
                           // SetFullScreenGUIMessage(const ECString&) 0x00605DB0
};
