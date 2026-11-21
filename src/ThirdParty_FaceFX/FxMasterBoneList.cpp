#include "../../include/OC3Ent/Face/FxMasterBoneList.h"

namespace OC3Ent {
namespace Face {
void FxFree(void*, int);
}
}

void FUN_00A19440(void*, void*);

// From src/ThirdParty_FaceFX/0x00A19870_FUN_00A19870.cpp
// FUNCTION: 0x00A19870
OC3Ent::Face::FxMasterBoneList::~FxMasterBoneList() {
    _ReadWriteBarrier();
    void* start = data;
    void* end = (char*)start + capacity * 0x58;
    FUN_00A19440(start, end);
    OC3Ent::Face::FxFree(data, count * 0x58);
    data = 0;
    capacity = 0;
    count = 0;
}

// From src/ThirdParty_FaceFX/0x00A198B0_FUN_00A198B0.cpp
// FUNCTION: 0x00A198B0
OC3Ent::Face::FxMasterBoneList::FxMasterBoneList()
{
    data = 0;
    count = 0;
    capacity = 0;
}

