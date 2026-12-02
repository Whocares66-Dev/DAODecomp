#include "MapNoteList.h"
#include "SmartData/TokenManager.h"

template <> void ECBase::ECDynArray<CCWayPoint *>::Clear(bool);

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
