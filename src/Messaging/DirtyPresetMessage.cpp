// Tactics preset messages (0x007AC020..0x007ACC30): all six messages share their Create() wave here.

#include "PCH/GUIPCH.h"
#include "DirtyPresetMessage.h"
#include "ECBase/ECString.h"
#include "LoadPresetMessage.h"
#include "SavePresetMessage.h"
#include "SetBehaviourMessage.h"
#include "RefreshTacticsDataMessage.h"
#include "ValidateActionMessage.h"
#include "Messages/DataStream.h"

extern "C" int __cdecl atexit(void(__cdecl *func)(void));

Messages::ClassInfo DirtyPresetMessage::s_classInfo = {-1, 0};

unsigned int DirtyPresetMessage::GetType::s_guard;

void FUN_00AD8660();

// From src/Messaging/0x007AC020_DirtyPresetMessage_GetType.cpp
// FUNCTION: 0x007AC020
void *DirtyPresetMessage::GetType()
{
    if ((DirtyPresetMessage::GetType::s_guard & 1) == 0)
    {
        DirtyPresetMessage::GetType::s_guard = DirtyPresetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC060_DirtyPresetMessage_InitType.cpp
// FUNCTION: 0x007AC060
void DirtyPresetMessage::InitType()
{
    if ((DirtyPresetMessage::GetType::s_guard & 1) == 0)
    {
        DirtyPresetMessage::GetType::s_guard = DirtyPresetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

Messages::ClassInfo LoadPresetMessage::s_classInfo = {-1, 0};

unsigned int LoadPresetMessage::GetType::s_guard;

// From src/Messaging/0x007AC0C0_LoadPresetMessage_GetType.cpp
// FUNCTION: 0x007AC0C0
void *LoadPresetMessage::GetType()
{
    if ((LoadPresetMessage::GetType::s_guard & 1) == 0)
    {
        LoadPresetMessage::GetType::s_guard = LoadPresetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC100_LoadPresetMessage_InitType.cpp
// FUNCTION: 0x007AC100
void LoadPresetMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

Messages::ClassInfo SavePresetMessage::s_classInfo = {-1, 0};

unsigned int SavePresetMessage::GetType::s_guard;

// From src/Messaging/0x007AC160_SavePresetMessage_GetType.cpp
// FUNCTION: 0x007AC160
void *SavePresetMessage::GetType()
{
    if ((SavePresetMessage::GetType::s_guard & 1) == 0)
    {
        SavePresetMessage::GetType::s_guard = SavePresetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC1A0_SavePresetMessage_InitType.cpp
// FUNCTION: 0x007AC1A0
void SavePresetMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

Messages::ClassInfo SetBehaviourMessage::s_classInfo = {-1, 0};

unsigned int SetBehaviourMessage::GetType::s_guard;

// From src/Messaging/0x007AC200_SetBehaviourMessage_GetType.cpp
// FUNCTION: 0x007AC200
void *SetBehaviourMessage::GetType()
{
    if ((SetBehaviourMessage::GetType::s_guard & 1) == 0)
    {
        SetBehaviourMessage::GetType::s_guard = SetBehaviourMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC240_SetBehaviourMessage_InitType.cpp
// FUNCTION: 0x007AC240
void SetBehaviourMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

Messages::ClassInfo RefreshTacticsDataMessage::s_classInfo = {-1, 0};

unsigned int RefreshTacticsDataMessage::GetType::s_guard;

// From src/Messaging/0x007AC2A0_RefreshTacticsDataMessage_GetType.cpp
// FUNCTION: 0x007AC2A0
void *RefreshTacticsDataMessage::GetType()
{
    if ((RefreshTacticsDataMessage::GetType::s_guard & 1) == 0)
    {
        RefreshTacticsDataMessage::GetType::s_guard = RefreshTacticsDataMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC2E0_RefreshTacticsDataMessage_InitType.cpp
// FUNCTION: 0x007AC2E0
void RefreshTacticsDataMessage::InitType()
{
    if ((RefreshTacticsDataMessage::GetType::s_guard & 1) == 0)
    {
        RefreshTacticsDataMessage::GetType::s_guard = RefreshTacticsDataMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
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

Messages::ClassInfo ValidateActionMessage::s_classInfo = {-1, 0};

unsigned int ValidateActionMessage::GetType::s_guard;

// From src/Messaging/0x007AC340_ValidateActionMessage_GetType.cpp
// FUNCTION: 0x007AC340
void *ValidateActionMessage::GetType()
{
    if ((ValidateActionMessage::GetType::s_guard & 1) == 0)
    {
        ValidateActionMessage::GetType::s_guard = ValidateActionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007AC380_ValidateActionMessage_InitType.cpp
// FUNCTION: 0x007AC380
void ValidateActionMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void LoadPresetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LoadPresetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LoadPresetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void LoadPresetMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00609010
void LoadPresetMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&presetIndex);
    input->ReadInt32(&presetType);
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
void SavePresetMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SavePresetMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SavePresetMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SavePresetMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SavePresetMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&presetIndex);
}

// From src/Messaging/0x007AC760_DirtyPresetMessage_Clone.cpp
// FUNCTION: 0x007AC760
void *DirtyPresetMessage::Clone()
{
    DirtyPresetMessage *p = new DirtyPresetMessage(*this);
    return p;
}

// From src/Messaging/0x007AC7D0_DirtyPresetMessage_GetName.cpp
// FUNCTION: 0x007AC7D0
void *DirtyPresetMessage::GetName()
{
    static ECBase::ECString s_name(L"DirtyPresetMessage");
    return &s_name;
}

// From src/Messaging/0x007AC840_LoadPresetMessage_Clone.cpp
// FUNCTION: 0x007AC840
void *LoadPresetMessage::Clone()
{
    return new LoadPresetMessage(*this);
}

// From src/Messaging/0x007AC8B0_LoadPresetMessage_GetName.cpp
// FUNCTION: 0x007AC8B0
void *LoadPresetMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadPresetMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetBehaviourMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SetBehaviourMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetBehaviourMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetBehaviourMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetBehaviourMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SetBehaviourMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&behaviour);
}

extern "C" int __cdecl atexit(void(__cdecl *func)(void));

// From src/Messaging/0x007AC920_SavePresetMessage_Clone.cpp
// FUNCTION: 0x007AC920
void *SavePresetMessage::Clone()
{
    return new SavePresetMessage(*this);
}

// From src/Messaging/0x007AC990_SavePresetMessage_GetName.cpp
// FUNCTION: 0x007AC990
void *SavePresetMessage::GetName()
{
    static ECBase::ECString s_name(L"SavePresetMessage");
    return &s_name;
}

// From src/Messaging/0x007ACA00_SetBehaviourMessage_Clone.cpp
// FUNCTION: 0x007ACA00
void *SetBehaviourMessage::Clone()
{
    return new SetBehaviourMessage(*this);
}

// From src/Messaging/0x007ACA70_SetBehaviourMessage_GetName.cpp
// FUNCTION: 0x007ACA70
void *SetBehaviourMessage::GetName()
{
    static ECBase::ECString s_name(L"SetBehaviourMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void RefreshTacticsDataMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshTacticsDataMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void RefreshTacticsDataMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void RefreshTacticsDataMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void RefreshTacticsDataMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&readItemTemplateFallback);
}

void FUN_00AD8660();

// From src/Messaging/0x007ACAE0_RefreshTacticsDataMessage_Clone.cpp
// FUNCTION: 0x007ACAE0
void *RefreshTacticsDataMessage::Clone()
{
    return new RefreshTacticsDataMessage(*this);
}

// From src/Messaging/0x007ACB50_RefreshTacticsDataMessage_GetName.cpp
// FUNCTION: 0x007ACB50
void *RefreshTacticsDataMessage::GetName()
{
    static ECBase::ECString s_name(L"RefreshTacticsDataMessage");
    return &s_name;
}

// From src/Messaging/0x007ACBC0_ValidateActionMessage_Clone.cpp
// FUNCTION: 0x007ACBC0
void *ValidateActionMessage::Clone()
{
    return new ValidateActionMessage(*this);
}

// From src/Messaging/0x007ACC30_ValidateActionMessage_GetName.cpp
// FUNCTION: 0x007ACC30
void *ValidateActionMessage::GetName()
{
    static ECBase::ECString s_name(L"ValidateActionMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ValidateActionMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ValidateActionMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ValidateActionMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ValidateActionMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void ValidateActionMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&data4);
}
