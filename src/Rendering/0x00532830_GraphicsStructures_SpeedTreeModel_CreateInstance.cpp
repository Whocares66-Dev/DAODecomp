// The shared header declares only the billboard method on SpeedTreeModel.
// Supply the model members used here until its full declaration is shared.
#define FillBillboardInstance(...) FillBillboardInstance(__VA_ARGS__); int pad0[0x1e8 / 4]; int instanceCount; void* CreateInstance()
#include "GraphicsStructures/SpeedTreeInstance.h"
#undef FillBillboardInstance
namespace GraphicsStructures {

// FUNCTION: 0x00532830
void* SpeedTreeModel::CreateInstance()
{
    SpeedTreeInstance* p = new SpeedTreeInstance(this, instanceCount);
    instanceCount = instanceCount + 1;
    return p;
}

}


