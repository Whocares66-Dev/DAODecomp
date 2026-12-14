// The original translation unit of the object 0x007C3950..0x007C4970 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Load uses the executable's out-of-line LocString assignment.
#include "PCH/WorldPCH.h"
#define LOCSTRING_ASSIGN
#include "CCWayPoint.h"
#undef LOCSTRING_ASSIGN
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "MapNoteList.h"
#include "Gff4/BlockRef.h"
#include "Gff4/FieldIds.h"
#include "SmartData/TokenManager.h"
#include "SmartData/IndexedPointerArrayTraits.h"
#include "SaveSchema.h"
#include "CCCreatureStats.h"
#include "CCObject.h"
#include "Command.h"
#include "CurrentActionQueue.h"
#include "Equipment.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "Gff4/FieldTypeCode.h"
#include "Inventory.h"
#include "ListItemLocation.h"
#include "PartyTactics.h"
#include "SaveGame.h"

extern CRules *g_rules;

extern ECBase::ECString g_emptyString;

static inline void SetString(Gff4::BlockRef &block, unsigned int id, const ECBase::ECString &value)
{
    block.SetStringById(id, &value);
}

// FUNCTION: 0x007C3950
void CCWayPoint::SetMapNoteText(ECBase::ECString arg)
{
    mapNote.GetValueAddress()->SetText(arg);
    mapNote.NotifyObservers();
}

// FUNCTION: 0x007C39C0
void CCWayPoint::SetMapNoteLocString(LocString arg)
{
    mapNote.Set(arg);
}

// FUNCTION: 0x007C3A30
CCWayPoint::CCWayPoint(unsigned int objectId) : CCObject(0xd, objectId), mapNote(LocString()), icon(ECBase::ECString())
{
    visible = 0;
    hasMapNote = 0;
    mapNoteEnabled = 0;
    mapNoteType = 0;
    AddNamedMember(L"MapNote", &mapNote);
    AddNamedMember(L"Icon", &icon);
}

// FUNCTION: 0x007C3C30
void CCWayPoint::SaveToStruct(Gff4::BlockRef *saveStruct)
{
    CCObject::SaveToStruct(saveStruct);
    saveStruct->SetUInt8(Gff4::FieldId::SavegameWaypointMapNote, hasMapNote);
    saveStruct->SetUInt8(Gff4::FieldId::SavegameWaypointMapNoteEnabled, mapNoteEnabled);
    saveStruct->SetUInt32(Gff4::FieldId::SavegameWaypointMapNoteType, mapNoteType);
    if (saveStruct->HasField(Gff4::FieldId::SavegameWaypointMapNoteLocText))
    {
        saveStruct->SetTlkString(Gff4::FieldId::SavegameWaypointMapNoteLocText, mapNote.GetValueAddress());
        SetString(*saveStruct, Gff4::FieldId::SavegameWaypointMapNoteText, L"");
        return;
    }
    LocString *note = mapNote.GetValueAddress();
    saveStruct->SetStringById(Gff4::FieldId::SavegameWaypointMapNoteText, note->GetText());
}

// FUNCTION: 0x007C3D60 SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007C3DE0 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCWayPoint *> >::GetMemberName

// FUNCTION: 0x007C3E60 SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x007C3E80 SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x007C3EB0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCWayPoint *> >::GetValue

// FUNCTION: 0x007C3F10 SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x007C3F90
MapNoteList::MapNoteList() : mapNotes(ECBase::ECDynArray<CCWayPoint *>(0))
{
    AddNamedMember(L"MapNotes", &mapNotes);
    SmartData::TokenManager::Get()->RegisterToken(L"MapNoteList", this);
}

// FUNCTION: 0x007C4120
MapNoteList::~MapNoteList()
{
    mapNotes.GetValueAddress()->Clear(false);
    mapNotes.NotifyObservers();
}

// FUNCTION: 0x007C41E0
unsigned int __cdecl SaveSchema::MakeWPT1Template(Gff4::RootedFile *writer)
{
    Gff4::Template t(0x31545057);
    CCObject::SaveSchema_IdTagPosition(&t, writer);
    CCObject::SaveSchema_Orientation(&t, writer);
    CCObject::SaveSchema_Active(&t, writer);
    AddField(t, Gff4::FieldId::SavegameWaypointMapNote, Gff4::kFieldTypeUint8);
    AddField(t, Gff4::FieldId::SavegameWaypointMapNoteEnabled, Gff4::kFieldTypeUint8);
    AddField(t, Gff4::FieldId::SavegameWaypointMapNoteType, Gff4::kFieldTypeUint32);
    AddField(t, Gff4::FieldId::SavegameWaypointMapNoteText, Gff4::kFieldTypeString);
    AddField(t, Gff4::FieldId::SavegameWaypointMapNoteLocText, Gff4::kFieldTypeTlkString);
    return writer->AddTemplate(&t);
}

// FUNCTION: 0x007C4300
MapNoteList::MapNotesAttribute *MapNoteList::GetMapNotes()
{
    if (s_instance == 0)
    {
        s_instance = new MapNoteList();
    }
    return &s_instance->mapNotes;
}

MapNoteList *MapNoteList::s_instance;

// FUNCTION: 0x007C4370
void CCWayPoint::UpdateMapNoteList()
{
    if (hasMapNote != 0 && mapNoteEnabled != 0)
    {
        unsigned int area = areaId;
        if (area != (unsigned int)-1 && area == g_clientExoApp->GetControlledCreatureAreaId())
        {
            {
                CCWayPoint *local = this;
                ECBase::ECDynArray<CCWayPoint *> *v = MapNoteList::GetMapNotes()->GetValueAddress();
                if (v->IndexOf(local) == -1)
                    v->push_back(local);
            }
            MapNoteList::GetMapNotes()->NotifyObservers();
            return;
        }
    }
    {
        CCWayPoint *local = this;
        MapNoteList::GetMapNotes()->GetValueAddress()->RemoveValue(local);
    }
    MapNoteList::GetMapNotes()->NotifyObservers();
}

// FUNCTION: 0x007C4420
CCWayPoint::~CCWayPoint()
{
    if (Area() != 0)
    {
        RemoveFromArea();
    }
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        module->RemoveNamedSlot(&tagText, CGameObject_data.Get());
    }
    {
        CCWayPoint *local = this;
        MapNoteList::GetMapNotes()->GetValueAddress()->RemoveValue(local);
    }
    MapNoteList::GetMapNotes()->NotifyObservers();
}

// FUNCTION: 0x007C4520
int CCWayPoint::Load(CResGFF *gff3, unsigned int *structId, Gff4::BlockRef *saveStruct)
{
    if (gff3)
    {
        int ok;
        int hasNote;
        CCObject::ReadFields(gff3, structId, 2);
        hasNote = gff3->ReadFieldBYTE(structId, "HasMapNote", &ok, 0);
        if (ok != 0 && hasNote != 0)
        {
            int enabled = gff3->ReadFieldBYTE(structId, "MapNoteEnabled", &ok, 0);
            int noteType = gff3->ReadFieldINT(structId, "MapNoteType", &ok, 0);
            LocString ls;
            ls = gff3->ReadFieldCExoLocString(structId, "MapNote", &ok, ls);
            if (ok != 0)
            {
                hasMapNote = hasNote;
                mapNoteEnabled = enabled;
                mapNoteType = noteType;
                SetMapNoteLocString(ls);
                int mt = mapNoteType;
                if (mt != 0)
                {
                    ECBase::ECString *address = icon.GetValueAddress();
                    g_rules->GetString(0x6a, mt, 0xbcddb871, address);
                    icon.NotifyObservers();
                }
            }
        }
    }
    else
    {
        if (saveStruct->block != 0)
        {
            CCObject::LoadFromStruct(saveStruct);
            unsigned char defaultByte = 0;
            hasMapNote = saveStruct->GetUInt8(Gff4::FieldId::SavegameWaypointMapNote, defaultByte);
            if (hasMapNote != 0)
            {
                defaultByte = 0;
                mapNoteEnabled = saveStruct->GetUInt8(Gff4::FieldId::SavegameWaypointMapNoteEnabled, defaultByte);
                unsigned int defType = 0;
                unsigned int t = saveStruct->GetRawDword(Gff4::FieldId::SavegameWaypointMapNoteType, defType);
                mapNoteType = t;
                if (t != 0)
                {
                    ECBase::ECString *address = icon.GetValueAddress();
                    g_rules->GetString(0x6a, t, 0xbcddb871, address);
                    icon.NotifyObservers();
                }
                if (saveStruct->HasField(Gff4::FieldId::SavegameWaypointMapNoteLocText) &&
                    !saveStruct->IsFieldUnset(Gff4::FieldId::SavegameWaypointMapNoteLocText))
                {
                    LocString ls;
                    ls = saveStruct->GetTlkString(Gff4::FieldId::SavegameWaypointMapNoteLocText, ls);
                    SetMapNoteLocString(ls);
                }
                else
                {
                    ECBase::ECString s =
                        saveStruct->GetStringById(Gff4::FieldId::SavegameWaypointMapNoteText, g_emptyString);
                    SetMapNoteText(s);
                }
            }
        }
    }
    typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                 SmartData::ObserverNotification>
        IdAttr;
    IdAttr *at = &CGameObject_data;
    unsigned int id = at->Get();
    ECBase::ECString *tag = &tagText;
    g_clientExoApp->GetModule()->SetNamedSlot(tag, id);
    UpdateMapNoteList();
    ECBase::ECString str;
    const wchar_t *p = tag->c_str();
    ECBase::ECString::Format(&str, L"(%u)%ls", at->Get(), p);
    vf70(str.c_str());
    vf64();
    return true;
}

// FUNCTION: 0x007C4910
void CCWayPoint::RequestAILevelUpdate(bool current)
{
    CCObject::RequestAILevelUpdate(current);
    UpdateMapNoteList();
}

// FUNCTION: 0x007C4930
void CCWayPoint::ForScript_SetMapPinState(int enabled)
{
    mapNoteEnabled = enabled;
    UpdateMapNoteList();
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
CCWayPoint *CCWayPoint::AsWayPoint()
{
    return this;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int CCWayPoint::GetHealth()
{
    return 1;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CCWayPoint::RestoreState()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CCWayPoint::Update()
{
}
