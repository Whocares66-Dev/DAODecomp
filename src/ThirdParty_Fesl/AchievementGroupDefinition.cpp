// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <stdio.h>
#include <EASTL/fixed_vector.h>
#include "Fesl/FeslUnknown_0041CE70.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/AchievementGroupDefinition.h"
#include "Fesl/NextChunkReader.h"
#include "DirtySDK/TagField.h"

// The reader's destructor is inline in this unit: its scalar deleting destructor (0x004224B0) is emitted here.
__forceinline Fesl::TagFieldReader::~TagFieldReader()
{
}

// From src/ThirdParty_Fesl/0x00422100_FUN_00422100.cpp
// FUNCTION: 0x00422100
Fesl::AchievementGroupDefinition::AchievementGroupDefinition()
{
    name[0] = 0;
}

// FUNCTION: 0x004224B0 Fesl::TagFieldReader::`scalar deleting destructor'
