#pragma once
// sizeof 0x6FC (structs.csv / matched files), 0 virtual slots own, 1 overrides.
#include "ECBase/ECDynArray.h"
#include "CCArea.h"
#include <vector>
#include <stddef.h>
namespace ECBase { class ECString; }

class CCWayPoint;
class SharedCharacterStage : public CCArea
{
  public:
    virtual ~SharedCharacterStage(); // override slot 0, 0x00707440
    // virtual ~SharedCharacterStage();  // override slot 0 of the table at +24,
    // 0x00707200 (not declared: secondary table) virtual ~SharedCharacterStage();
    // // override slot 0 of the table at +204, 0x007071E0 (not declared:
    // secondary table) virtual ~SharedCharacterStage();  // override slot 4 of
    // the table at +212, 0x00707210 (not declared: secondary table) virtual
    // ~SharedCharacterStage();  // override slot 2 of the table at +220,
    // 0x00707230 (not declared: secondary table) virtual ~SharedCharacterStage();
    // // override slot 1 of the table at +240, 0x007071F0 (not declared:
    // secondary table) virtual ~SharedCharacterStage();  // override slot 0 of
    // the table at +244, 0x00707220 (not declared: secondary table)
    void GatherWaypoints();                           // 0x00707240
    ECBase::ECDynArray<CCWayPoint *> GetObjectList(); // 0x0076AE60
    SharedCharacterStage(ECBase::ECString *name);                 // 0x007072E0

    // +0x6E8: read/written by RestorePreviousActive (0x00707020) and
    // ActivateSavingPrevious (0x00707040), currently declared on CCArea to match
    // DAOAddressLibrary's class name.
    CCArea *previousActiveArea;               // +0x6E8
    ECBase::ECDynArray<CCWayPoint *> objects; // +0x6EC
};
typedef char SharedCharacterStage_off_objects[offsetof(SharedCharacterStage, objects) == 0x6EC ? 1 : -1];
typedef char SharedCharacterStage_size[sizeof(SharedCharacterStage) == 0x6FC ? 1 : -1];
