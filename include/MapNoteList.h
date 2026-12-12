#pragma once

#include "CCWayPoint.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"

class MapNoteList : public SmartData::SmartObject
{
  public:
    typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>
        MapNotesAttribute;

    MapNoteList();                           // 0x007C3F90
    virtual ~MapNoteList();                  // 0x007C4120
    static MapNotesAttribute *GetMapNotes(); // 0x007C4300
    static MapNoteList *s_instance;          // 0x00C38D30

    MapNotesAttribute mapNotes; // +0x58
};
