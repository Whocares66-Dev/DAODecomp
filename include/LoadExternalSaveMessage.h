#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"

class LoadExternalSaveMessage : public Messages::GameMessage
{
  public:
    LoadExternalSaveMessage();
    LoadExternalSaveMessage(const LoadExternalSaveMessage &other);
    virtual void *GetType();
    struct GetType
    {
        static unsigned int s_guard;
    };
    virtual void *Clone();
    virtual void InitType();
    virtual ~LoadExternalSaveMessage()
    {
    }
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    ECBase::ECString name;
};
