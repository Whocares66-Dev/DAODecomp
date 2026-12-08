#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
class LoadPresetMessage : public Messages::GameMessage
{
  public:
    LoadPresetMessage() : Messages::GameMessage()
    {
        presetIndex = 0;
        presetType = 0;
    }
    LoadPresetMessage(const LoadPresetMessage &other) : Messages::GameMessage(other)
    {
        presetIndex = other.presetIndex;
        presetType = other.presetType;
    }
    static Messages::Message *Create();
    virtual void Read(Messages::DataStream *ar);
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int presetIndex;
    int presetType;
};
