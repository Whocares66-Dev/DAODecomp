#pragma once

#include "dao_vc8_intrin.h"

namespace OC3Ent {
namespace Face {
class FxMasterBoneList {
public:
    virtual ~FxMasterBoneList();  // slot 0, 0x00A198D0
    FxMasterBoneList();
    void* data;  // +0x4 own, 1 files; also: int unk4 (own, 1 files)
    int count;  // +0x8 own, 1 files; also: int unk8 (own, 1 files)
    int capacity;  // +0xC own, 1 files; also: int unkC (own, 1 files)
};

class FxArchive;
FxArchive& __cdecl operator<<(FxArchive& arc, FxMasterBoneList& bones);  // 0x00A19920
}
}
