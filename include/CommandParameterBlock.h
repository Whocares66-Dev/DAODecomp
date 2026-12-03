#pragma once
// sizeof 0x2C (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECString.h"
#include <stddef.h>

class CommandParameterBlock
{
  public:
    CommandParameterBlock(); // 0x0069F670
    // inline: SwitchModalAbilityOff 0x006B9970 stores only the speed (1.0f at
    // +0xC) before its own fields
    explicit CommandParameterBlock(float speed)
    {
        this->speed = speed;
    }

    int animationId;       // +0x0
    int playFlag;          // +0x4
    int animationType;     // +0x8
    float speed;           // +0xC
    ECBase::ECString name; // +0x10
};
typedef char CommandParameterBlock_off_animationId[offsetof(CommandParameterBlock, animationId) == 0x0 ? 1 : -1];
typedef char CommandParameterBlock_off_playFlag[offsetof(CommandParameterBlock, playFlag) == 0x4 ? 1 : -1];
typedef char CommandParameterBlock_off_animationType[offsetof(CommandParameterBlock, animationType) == 0x8 ? 1 : -1];
typedef char CommandParameterBlock_off_speed[offsetof(CommandParameterBlock, speed) == 0xC ? 1 : -1];
typedef char CommandParameterBlock_off_name[offsetof(CommandParameterBlock, name) == 0x10 ? 1 : -1];
typedef char CommandParameterBlock_size[sizeof(CommandParameterBlock) == 0x2C ? 1 : -1];
