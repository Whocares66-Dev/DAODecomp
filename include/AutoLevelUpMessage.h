#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class AutoLevelUpMessage : public Messages::GameMessage
{
  public:
    // Out of line at 0x0064DC30 (CVirtualMachineCommands::STARTCHARGEN calls it; GameModeExplore::AutoLevelUpParty
    // expands it).
    AutoLevelUpMessage(int id) : value(id)
    {
    }
    AutoLevelUpMessage() : value(0)
    {
    }
    static Messages::Message *Create();
    virtual void Read(Messages::DataStream *stream); // slot 5, 0x007749C0 (folded:
                                     // Messages::Message::Read_UInt)
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::GameMessage::StaticClassInfo())
    unsigned int value;
};
