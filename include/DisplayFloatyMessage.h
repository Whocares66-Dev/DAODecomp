#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
class DisplayFloatyMessage : public Messages::GameMessage
{
  public:
    DisplayFloatyMessage();
    DisplayFloatyMessage(const DisplayFloatyMessage &other);
    DisplayFloatyMessage(int object, const ECBase::ECString &t, int style, int colour, float duration);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual ~DisplayFloatyMessage();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    unsigned int objectId;
    ECBase::ECString text;
    unsigned int style;
    unsigned int colour;
    float duration;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
