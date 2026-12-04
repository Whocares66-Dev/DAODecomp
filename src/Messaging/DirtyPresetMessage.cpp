// The original translation unit of the object 0x007AC480..0x007AC760 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "DirtyPresetMessage.h"
#include "ECBase/ECString.h"

#include "LoadPresetMessage.h"

#include "SavePresetMessage.h"

#include "SetBehaviourMessage.h"

#include "RefreshTacticsDataMessage.h"

extern "C" int __cdecl atexit(void(__cdecl *func)(void));

#include "ValidateActionMessage.h"

void FUN_00AD8660();

// From src/Messaging/0x007AC480_DirtyPresetMessage_Create.cpp
// FUNCTION: 0x007AC480
void *DirtyPresetMessage::Create()
{
    DirtyPresetMessage *p = new DirtyPresetMessage();
    return p;
}

// From src/Messaging/0x007AC4E0_LoadPresetMessage_Create.cpp
// FUNCTION: 0x007AC4E0
void *LoadPresetMessage::Create()
{
    return new LoadPresetMessage();
}

// From src/Messaging/0x007AC560_SavePresetMessage_Create.cpp
// FUNCTION: 0x007AC560
void *SavePresetMessage::Create()
{
    return new SavePresetMessage();
}

// From src/Messaging/0x007AC5E0_SetBehaviourMessage_Create.cpp
// FUNCTION: 0x007AC5E0
void *SetBehaviourMessage::Create()
{
    return new SetBehaviourMessage();
}

// From src/Messaging/0x007AC660_RefreshTacticsDataMessage_Create.cpp
// FUNCTION: 0x007AC660
void *RefreshTacticsDataMessage::Create()
{
    return new RefreshTacticsDataMessage();
}

// From src/Messaging/0x007AC6E0_ValidateActionMessage_Create.cpp
// FUNCTION: 0x007AC6E0
void *ValidateActionMessage::Create()
{
    return new ValidateActionMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DirtyPresetMessage::Read(void *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void DirtyPresetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DirtyPresetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void DirtyPresetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void DirtyPresetMessage::vf20(int, int, int, int)
{
}
