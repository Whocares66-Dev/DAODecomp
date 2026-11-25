#include "GraphicsStructures/SpeedTreeInstance.h"
namespace GraphicsStructures {

// FUNCTION: 0x00532830
void* SpeedTreeModel::CreateInstance()
{
    SpeedTreeInstance* p = new SpeedTreeInstance(this, instanceCount);
    instanceCount = instanceCount + 1;
    return p;
}

}
