#include "MapNoteList.h"

template<> void ECBase::ECDynArray<CCWayPoint*>::Clear(bool);

// FUNCTION: 0x007C4120
MapNoteList::~MapNoteList()
{
    mapNotes.GetValueAddress()->Clear(false);
    mapNotes.NotifyObservers();
}

// FUNCTION: 0x007C4300
void* MapNoteList::GetMapNotes()
{
    if (s_instance == 0) {
        s_instance = new MapNoteList();
    }
    return &s_instance->mapNotes;
}
