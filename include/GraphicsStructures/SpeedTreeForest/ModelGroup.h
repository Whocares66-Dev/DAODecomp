#pragma once
#include "ECBase/ECDynArray.h"

namespace GraphicsStructures {
class SpeedTreeInstance;
namespace SpeedTreeForest {
class ModelGroup {
public:
    ModelGroup();
    void* model;  // +0x0
    ECBase::ECDynArray<SpeedTreeInstance*> instances;  // +0x4 (the count constructor 0x0040D610 is folded for 4-byte elements)
    ECBase::ECDynArray<SpeedTreeInstance*> pendingInstances;  // +0x14
    ECBase::ECDynArray<SpeedTreeInstance*> thirdList;  // +0x24
    unsigned char anyVisible;  // +0x34
    char pad_0035[0x3];  // +0x35 to the end, unproven
};
}
}
