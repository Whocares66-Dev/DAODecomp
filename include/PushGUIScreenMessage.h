#pragma once
#include "Messages/GameMessage.h"
#include <xstring>
#include "ECBase/ECString.h"

class PushGUIScreenMessage : public Messages::GameMessage
{
  public:
    PushGUIScreenMessage();
    PushGUIScreenMessage(const ECBase::ECString &name); // 0x0051B200: copy-constructs name (+0x04) from it
    PushGUIScreenMessage(const PushGUIScreenMessage &);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual ~PushGUIScreenMessage()
    {
    }
    virtual void Read(void *);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
    ECBase::ECString name; // +0x04 (HandleMessage_PushGUIScreenMessage 0x00610D20 passes its
                           // address to SceneIdByName, slot 12, const ECString&)
};
