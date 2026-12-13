// The original translation unit of the object 0x0079BDA0..0x0079C330 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#include "CScriptEvent.h"
#include "CAIEvent.h"
#include "Gff4/FieldIds.h"
#include "Gff4/FieldTypeCode.h"
#include "Gff4/Template.h"
#include "Math/Math.h"

// From src/AI/0x0079BDA0_CAIEvent_CAIEvent.cpp
// FUNCTION: 0x0079BDA0
CAIEvent::CAIEvent()
{
    dueDay = 0;
    dueMilliseconds = 0;
    callerId = 0xffffffff;
    targetId = 0xffffffff;
    kind = 0;
    payload.data = 0;
}

// From src/AI/0x0079BDC0_CAIEvent_CAIEvent.cpp
// FUNCTION: 0x0079BDC0
CAIEvent::~CAIEvent()
{
}

// From src/AI/0x0079BDF0_CAIEvent_GetSaveStructType.cpp
// FUNCTION: 0x0079BDF0
unsigned int CAIEvent::GetSaveStructType()
{
    switch (kind)
    {
    case 10:
        return s_saveTemplateScript;
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 16:
        return s_saveTemplateBase;
    case 27:
        return s_saveTemplateBase;
    default:
        return s_saveTemplateBase;
    }
}

// From src/AI/0x0079BE40_CAIEvent_WriteBaseToSave.cpp
// FUNCTION: 0x0079BE40
void CAIEvent::WriteBaseToSave(Gff4::BlockRef *saveStruct)
{
    saveStruct->SetUInt32(Gff4::FieldId::SavegameEventDay, dueDay);
    saveStruct->SetUInt32(Gff4::FieldId::SavegameEventTime, dueMilliseconds);
    ObjectId objectId = callerId;
    saveStruct->SetUInt32(Gff4::FieldId::SavegameEventCallerID, objectId);
    objectId = targetId;
    saveStruct->SetUInt32(Gff4::FieldId::SavegameEventTargetID, objectId);
    saveStruct->SetUInt32(Gff4::FieldId::SavegameEventID, kind);
}

// From src/AI/0x0079BED0_CAIEvent_WriteToSaveWithData.cpp
// FUNCTION: 0x0079BED0
void CAIEvent::WriteToSaveWithData(Gff4::BlockRef *saveStruct)
{
    WriteBaseToSave(saveStruct);
    if (payload.ScriptEvent() != 0)
    {
        Gff4::BlockRef local = saveStruct->GetStructField(Gff4::FieldId::SavegameEventScript);
        payload.ScriptEvent()->WriteToSave(&local);
    }
}

// From src/AI/0x0079BF10_CAIEvent_WriteToSave.cpp
// FUNCTION: 0x0079BF10
void CAIEvent::WriteToSave(Gff4::BlockRef *saveStruct)
{
    switch (kind)
    {
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 16:
    case 27:
        WriteBaseToSave(saveStruct);
        break;
    case 10:
    case 24:
        WriteToSaveWithData(saveStruct);
        break;
    default:
        WriteBaseToSave(saveStruct);
        break;
    }
}

// From src/AI/0x0079BF60_CAIEvent_ReadBaseFromSave.cpp
// FUNCTION: 0x0079BF60
int CAIEvent::ReadBaseFromSave(Gff4::BlockRef *saveStruct)
{
    dueDay = saveStruct->GetRawDword(Gff4::FieldId::SavegameEventDay, dueDay);
    dueMilliseconds = saveStruct->GetRawDword(Gff4::FieldId::SavegameEventTime, dueMilliseconds);
    callerId = saveStruct->GetRawDword(Gff4::FieldId::SavegameEventCallerID, callerId);
    targetId = saveStruct->GetRawDword(Gff4::FieldId::SavegameEventTargetID, targetId);
    kind = saveStruct->GetRawDword(Gff4::FieldId::SavegameEventID, kind);
    payload.data = 0;
    return true;
}

// From src/AI/0x0079C000_CAIEvent_ReadFromSaveWithData.cpp
// FUNCTION: 0x0079C000
int CAIEvent::ReadFromSaveWithData(Gff4::BlockRef *saveStruct)
{
    int ok = ReadBaseFromSave(saveStruct);
    CScriptEvent *ev = new CScriptEvent();
    if (ev != 0)
    {
        Gff4::BlockRef buf = saveStruct->GetStructField(Gff4::FieldId::SavegameEventScript);
        ok &= ev->ReadFromSave(&buf);
    }
    if (ok == 0)
    {
        delete ev;
        ev = 0;
    }
    payload.data = ev;
    return ok;
}

// From src/AI/0x0079C0C0_CAIEvent_ReadFromSave.cpp
// FUNCTION: 0x0079C0C0
int CAIEvent::ReadFromSave(Gff4::BlockRef *saveStruct)
{
    int result = 0;
    unsigned int local = 0;
    int type = saveStruct->GetRawDword(Gff4::FieldId::SavegameEventID, local);
    switch (type)
    {
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 16:
    case 27:
        result = ReadBaseFromSave(saveStruct);
        break;
    case 10:
    case 24:
        result = ReadFromSaveWithData(saveStruct);
        break;
    default:
        break;
    }
    return result;
}

// From src/AI/0x0079C140_CAIEvent_DefineSaveStruct.cpp
// FUNCTION: 0x0079C140
void CAIEvent::DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    templ->AddField(Gff4::FieldId::SavegameEventDay, Gff4::FieldType(Gff4::kFieldTypeUint32));
    templ->AddField(Gff4::FieldId::SavegameEventTime, Gff4::FieldType(Gff4::kFieldTypeUint32));
    templ->AddField(Gff4::FieldId::SavegameEventCallerID, Gff4::FieldType(Gff4::kFieldTypeUint32));
    templ->AddField(Gff4::FieldId::SavegameEventTargetID, Gff4::FieldType(Gff4::kFieldTypeUint32));
    templ->AddField(Gff4::FieldId::SavegameEventID, Gff4::FieldType(Gff4::kFieldTypeUint32));
}

// From src/AI/0x0079C1B0_CAIEvent_DefineScriptEventSaveStruct.cpp
// FUNCTION: 0x0079C1B0
void __cdecl CAIEvent::DefineScriptEventSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    DefineSaveStruct(templ, registry);
    templ->AddField(Gff4::FieldId::SavegameEventScript,
                    Gff4::FieldType(CScriptEvent::DefineSaveStruct(registry) | 0x40000000));
}

// From src/AI/0x0079C1F0_CAIEvent_RegisterSaveStructs.cpp
// FUNCTION: 0x0079C1F0
void CAIEvent::RegisterSaveStructs(Gff4::RootedFile *registry)
{
    Gff4::Template a(0x53414245);
    DefineSaveStruct(&a, registry);
    s_saveTemplateBase = registry->AddTemplate(&a);
    Gff4::Template b(0x52435345);
    DefineScriptEventSaveStruct(&b, registry);
    s_saveTemplateScript = registry->AddTemplate(&b);
}

unsigned int CAIEvent::s_saveTemplateBase;

unsigned int CAIEvent::s_saveTemplateScript;

#define MAXM(a, b) (((a) > (b)) ? (a) : (b))
#define MINM(a, b) (((a) < (b)) ? (a) : (b))

// FUNCTION: 0x0079C2D0
float __cdecl Math::Clamp(float value, float maximum, float minimum)
{
    return MINM(MAXM(value, minimum), maximum);
}
