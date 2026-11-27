#include "MapNoteList.h"

template<> void ECBase::ECDynArray<CCWayPoint*>::Clear(bool);

// FUNCTION: 0x007C4120
MapNoteList::~MapNoteList()
{
    mapNotes.GetValueAddress()->Clear(false);
    mapNotes.NotifyObservers();
}
