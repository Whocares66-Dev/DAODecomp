#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
class SetFullScreenGUIMessage : public Messages::GameMessage {
public:
    SetFullScreenGUIMessage();
    SetFullScreenGUIMessage(const ECBase::ECString&);
    SetFullScreenGUIMessage(const SetFullScreenGUIMessage&);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~SetFullScreenGUIMessage();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    struct GetType { static unsigned int s_guard; };
    static Messages::ClassInfo s_classInfo;
    static void* Create();
    ECBase::ECString name;
};
