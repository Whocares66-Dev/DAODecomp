#pragma once
// Drafted by tools/gen_headers.py for MapNoteList: verify and fix; every line
// is from what matched files prove. sizeof 0x74 (structs.csv / matched files),
// 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
#include "CCWayPoint.h"
class CCWayPoint;

class MapNoteList : public SmartData::SmartObject
{
  public:
    virtual ~MapNoteList(); // override slot 4, 0x007C41C0
    // virtual ~MapNoteList();  // override slot 2 of the table at +8, 0x007C4110
    // (not declared: secondary table) virtual ~MapNoteList();  // override slot 1
    // of the table at +28, 0x007C40F0 (not declared: secondary table) virtual
    // ~MapNoteList();  // override slot 0 of the table at +32, 0x007C4100 (not
    // declared: secondary table)
    static void *GetMapNotes();     // 0x007C4300
    static MapNoteList *s_instance; // 0x00C38D30
    MapNoteList();                  // 0x007C3F90

    SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>
        mapNotes; // +0x58 structs.csv
};
typedef char MapNoteList_off_mapNotes[offsetof(MapNoteList, mapNotes) == 0x58 ? 1 : -1];
typedef char MapNoteList_size[sizeof(MapNoteList) == 0x74 ? 1 : -1];
