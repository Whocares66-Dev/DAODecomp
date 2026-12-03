#pragma once

#include "dao_vc8_intrin.h"
#include "OC3Ent/Face/FxMasterBoneListEntry.h"

namespace OC3Ent
{
namespace Face
{
class FxCompiledFaceGraph;
class FxFaceGraph;

class FxMasterBoneList
{
  public:
    virtual inline ~FxMasterBoneList(); // slot 0, 0x00A198D0
    FxMasterBoneList();
    void LinkToFaceGraph(FxFaceGraph *graph,
                         FxCompiledFaceGraph *compiled); // 0x00A19360

    // Base pose of bone index (the entry's own bone).
    __forceinline const FxBone &GetRefBone(unsigned int index) const
    {
        return bones.data[index].bone;
    }

    FxArray<FxMasterBoneListEntry> bones; // +0x4
};

class FxArchive;
FxArchive &__cdecl operator<<(FxArchive &arc,
                              FxMasterBoneList &bones); // 0x00A19920
} // namespace Face
} // namespace OC3Ent
