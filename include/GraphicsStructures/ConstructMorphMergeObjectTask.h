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
                                  const ECBase::ECString &name, int w58, int pool, int w4c, int w50,
                                  int w54); // 0x005794F0

    Multithreading::Event *completionEvent;               // +0x1C
    ECBase::ECDynArray<ECBase::ECString> *mergePartNames; // +0x20
    Multithreading::SynchSafePointer<Morph> morph;        // +0x24
    bool highLod;                                         // +0x2C
    char pad_002D[0x3];
    ECBase::ECString objectName; // +0x30
    int field4C;                 // +0x4C
    int field50;                 // +0x50
    int field54;                 // +0x54
    int field58;                 // +0x58
    unsigned int memoryPoolId;   // +0x5C
};

} // namespace GraphicsStructures
