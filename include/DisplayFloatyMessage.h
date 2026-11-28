#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
class DisplayFloatyMessage : public Messages::GameMessage
{
  public:
    DisplayFloatyMessage();
    DisplayFloatyMessage(const DisplayFloatyMessage &other);
    DisplayFloatyMessage(int object, const ECBase::ECString &t, int style, int colour, float duration);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual ~DisplayFloatyMessage();
    virtual void Read(void *stream);
    static void *Create();
    int objectId;
    ECBase::ECString text;
    int style;
    unsigned int colour;
    float duration;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
