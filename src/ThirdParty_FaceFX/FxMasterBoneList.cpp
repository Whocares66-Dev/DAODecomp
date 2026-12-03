#include "OC3Ent/Face/FxMasterBoneList.h"

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A19360
void FxMasterBoneList::LinkToFaceGraph(FxFaceGraph *graph, FxCompiledFaceGraph *compiled)
{
    unsigned i = 0;
    unsigned n = bones.count;
    if (n > 0)
    {
        do
        {
            bones.data[i].LinkToFaceGraph(graph, compiled);
            ++i;
        } while (--n != 0);
    }
}

// FUNCTION: 0x00A19870
FxMasterBoneList::~FxMasterBoneList()
{
    _ReadWriteBarrier();
}

// FUNCTION: 0x00A198B0
FxMasterBoneList::FxMasterBoneList()
{
}

} // namespace Face
} // namespace OC3Ent
