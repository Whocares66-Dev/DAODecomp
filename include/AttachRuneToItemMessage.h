#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
class AttachRuneToItemMessage : public Messages::GameMessage
{
  public:
    AttachRuneToItemMessage() : runeItemId(0), slotIndex(0)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    unsigned int runeItemId;
    unsigned int slotIndex;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};
