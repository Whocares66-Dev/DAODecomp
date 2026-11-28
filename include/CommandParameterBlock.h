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
        unkC = speed;
    }

    int unk0;              // +0x0
    int unk4;              // +0x4
    int unk8;              // +0x8
    float unkC;            // +0xC
    ECBase::ECString name; // +0x10
};
typedef char CommandParameterBlock_off_unk0[offsetof(CommandParameterBlock, unk0) == 0x0 ? 1 : -1];
typedef char CommandParameterBlock_off_unk4[offsetof(CommandParameterBlock, unk4) == 0x4 ? 1 : -1];
typedef char CommandParameterBlock_off_unk8[offsetof(CommandParameterBlock, unk8) == 0x8 ? 1 : -1];
typedef char CommandParameterBlock_off_unkC[offsetof(CommandParameterBlock, unkC) == 0xC ? 1 : -1];
typedef char CommandParameterBlock_off_name[offsetof(CommandParameterBlock, name) == 0x10 ? 1 : -1];
typedef char CommandParameterBlock_size[sizeof(CommandParameterBlock) == 0x2C ? 1 : -1];
