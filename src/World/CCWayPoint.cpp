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
#include "Core/Vector.h"
#include "MapNoteList.h"
#include "Gff4/BlockRef.h"
#include "CCWayPointFunctions.h"

extern CRules *g_rules;

extern ECBase::ECString g_emptyString;

static inline void SetString(Gff4::BlockRef &block, unsigned int id, const ECBase::ECString &value)
{
    block.SetStringById(id, const_cast<ECBase::ECString *>(&value));
}

#include "SmartData/TokenManager.h"
#include "SaveSchema.h"
#include "CCCreatureStats.h"
#include "CCObject.h"
#include "Command.h"
#include "CurrentActionQueue.h"
#include "Equipment.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "Inventory.h"
#include "ListItemLocation.h"
#include "PartyTactics.h"
#include "SaveGame.h"

static inline void AddField(Gff4::Template *builder, unsigned int id, unsigned int value)
{
    builder->AddField(id, Gff4::FieldType(value));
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
    Gff4::BlockRef *block = saveStruct;
    void *scratch;
    CCObject::SaveToStruct(saveStruct);
    *reinterpret_cast<unsigned char *>(&scratch) = static_cast<unsigned char>(hasMapNote);
    block->SetUInt8(0x4146, &scratch);
    *reinterpret_cast<unsigned char *>(&scratch) = static_cast<unsigned char>(mapNoteEnabled);
    block->SetUInt8(0x4147, &scratch);
    scratch = reinterpret_cast<void *>(mapNoteType);
    block->SetUInt32(0x4149, &scratch);
    if (block->HasField(0x414a))
    {
        block->SetTlkString(0x414a, mapNote.GetValueAddress());
        SetString(*block, 0x4148, L"");
        return;
    }
    LocString *note = mapNote.GetValueAddress();
    block->SetStringById(0x4148, note->GetText());
}

// FUNCTION: 0x007C3D60 SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007C3DE0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCWayPoint *> >::GetMemberName(
    ECBase::ECDynArray<CCWayPoint *> *, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x007C3E60 SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x007C3E80 SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x007C3EB0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCWayPoint *> >::GetValue()
{
    CCWayPoint *p = (*view)[index];
    if (p != 0)
        return (void *)((char *)p + 0x34);
    return (void *)0;
}

// FUNCTION: 0x007C3F10 SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCWayPoint *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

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

// From src/Save/0x007C41E0_SaveSchema_MakeWPT1Template.cpp
// FUNCTION: 0x007C41E0
void *__cdecl SaveSchema::MakeWPT1Template(void *writer)
{
    Gff4::Template t(0x31545057);
    CCObject::SaveSchema_IdTagPosition(&t, (int)writer);
    CCObject::SaveSchema_Orientation(&t, (int)writer);
    CCObject::SaveSchema_Active(&t, (int)writer);
    AddField(&t, 0x4146, 0U);
    AddField(&t, 0x4147, 0U);
    AddField(&t, 0x4149, 4U);
    AddField(&t, 0x4148, 0xeU);
    AddField(&t, 0x414a, 0x11U);
    return (void *)((Gff4::RootedFile *)writer)->AddTemplate(&t);
}

// FUNCTION: 0x007C4300
void *MapNoteList::GetMapNotes()
{
    if (s_instance == 0)
    {
        s_instance = new MapNoteList();
    }
    return &s_instance->mapNotes;
}

MapNoteList *MapNoteList::s_instance;

typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup> MapNotesAttribute;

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
                ECBase::ECDynArray<CCWayPoint *> *v =
                    static_cast<MapNotesAttribute *>(MapNoteList::GetMapNotes())->GetValueAddress();
                if (reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(v)->IndexOf(
                        reinterpret_cast<const unsigned int &>(local)) == -1)
                    v->push_back(local);
            }
            static_cast<MapNotesAttribute *>(MapNoteList::GetMapNotes())->NotifyObservers();
            return;
        }
    }
    {
        CCWayPoint *local = this;
        reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(
            static_cast<MapNotesAttribute *>(MapNoteList::GetMapNotes())->GetValueAddress())
            ->RemoveValue(reinterpret_cast<const unsigned int &>(local));
    }
    static_cast<MapNotesAttribute *>(MapNoteList::GetMapNotes())->NotifyObservers();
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
        reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(
            static_cast<MapNotesAttribute *>(MapNoteList::GetMapNotes())->GetValueAddress())
            ->RemoveValue(reinterpret_cast<const unsigned int &>(local));
    }
    static_cast<MapNotesAttribute *>(MapNoteList::GetMapNotes())->NotifyObservers();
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
        unsigned char defaultByte;
        Gff4::BlockRef *r = saveStruct;
        if (saveStruct->block != 0)
        {
            CCObject::LoadFromStruct(saveStruct);
            hasMapNote = (defaultByte = 0, r->GetUInt8(0x4146, &defaultByte));
            if (hasMapNote != 0)
            {
                mapNoteEnabled = (defaultByte = 0, r->GetUInt8(0x4147, &defaultByte));
                unsigned int defType = 0;
                unsigned int t = r->GetRawDword(0x4149, &defType);
                mapNoteType = t;
                if (t != 0)
                {
                    ECBase::ECString *address = icon.GetValueAddress();
                    g_rules->GetString(0x6a, t, 0xbcddb871, address);
                    icon.NotifyObservers();
                }
                if (r->HasField(0x414a) && !r->IsFieldUnset(0x414a))
                {
                    LocString ls;
                    ls = r->GetTlkString(0x414a, ls);
                    SetMapNoteLocString(ls);
                }
                else
                {
                    ECBase::ECString s = r->GetStringById(0x4148, g_emptyString);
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

// From src/World/0x007C4910_CCWayPoint_RequestAILevelUpdate.cpp
// FUNCTION: 0x007C4910
void CCWayPoint::RequestAILevelUpdate(bool current)
{
    CCObject::RequestAILevelUpdate(current);
    UpdateMapNoteList();
}

// From src/World/0x007C4930_CCWayPoint_ForScript_SetMapPinState.cpp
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
