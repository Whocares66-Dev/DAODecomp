#pragma once

#include <stddef.h>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/Event.h"
#include "Multithreading/SynchSafePointer.h"
#include "GraphicsStructures/ConstructTask.h"
#include "GraphicsStructures/Morph.h"

namespace GraphicsStructures
{

class ConstructMorphMergeObjectTask : public GraphicsStructures::ConstructTask
{
  public:
    virtual ~ConstructMorphMergeObjectTask(); // 0x005795F0
    virtual int Execute(float timeout);       // 0x00572DC0
    ConstructMorphMergeObjectTask(Multithreading::Event *event, ECBase::ECDynArray<ECBase::ECString> *partNames,
                                  Multithreading::SynchSafePointer<Morph> morphHandle, bool flag,
                                  const ECBase::ECString &name, int limit, int pool, int objectId, int actorObjectId,
                                  int groupsMask); // 0x005794F0

    Multithreading::Event *completionEvent;               // +0x1C
    ECBase::ECDynArray<ECBase::ECString> *mergePartNames; // +0x20
    Multithreading::SynchSafePointer<Morph> morph;        // +0x24
    bool highLod;                                         // +0x2C
    char pad_002D[0x3];
    ECBase::ECString objectName; // +0x30
    int objectId;                // +0x4C (Execute 0x00572DC0 passes the four to CreateMergeObjectDirect)
    int actorObjectId;           // +0x50
    int groupsMask;              // +0x54
    int limit;                   // +0x58
    unsigned int memoryPoolId;   // +0x5C
};

} // namespace GraphicsStructures
