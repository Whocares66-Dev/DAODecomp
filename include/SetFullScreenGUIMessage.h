#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
class SetFullScreenGUIMessage : public Messages::GameMessage
{
  public:
    SetFullScreenGUIMessage();
    SetFullScreenGUIMessage(const ECBase::ECString &);
    SetFullScreenGUIMessage(const SetFullScreenGUIMessage &);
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
    static Messages::Message *Create();
    ECBase::ECString name;
};
