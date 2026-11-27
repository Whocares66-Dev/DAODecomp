#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxFaceGraph.h"
#include <new>

namespace OC3Ent {
namespace Face {

template<>
__forceinline FxArray<FxFaceGraphNode*>::~FxArray()
{
    FxFree(data, capacity * sizeof(FxFaceGraphNode*));
    data = 0;
    count = 0;
    capacity = 0;
}

extern FxClass* DAT_00C4BDA0;
FxClass* CreateFxObjectClass();
FxObject* FUN_00A162A0();

extern FxClass* DAT_00C4BDC4;
FxClass* CreateFxFaceGraphClass();

// FUNCTION: 0x00A15960
void DestroyNodeGroups(FxFaceGraphNodeGroup* first, FxFaceGraphNodeGroup* last)
{
    for (; first != last; ++first) {
        if (first)
            first->~FxFaceGraphNodeGroup();
    }
}

// FUNCTION: 0x00A162A0
FxObject* FUN_00A162A0()
{
    return new FxFaceGraph;
}

// FUNCTION: 0x00A16310
FxClass* CreateFxFaceGraphClass()
{
    return new FxClass("FxFaceGraph", 1,
        DAT_00C4BDA0 ? DAT_00C4BDA0 : (DAT_00C4BDA0 = CreateFxObjectClass()),
        sizeof(FxFaceGraph), FUN_00A162A0);
}

}
}
