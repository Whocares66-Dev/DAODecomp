#include "GraphicsStructures/ObjectNodeVFXMesh.h"
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {




// FUNCTION: 0x00559FC0
void* ObjectNodeVFXMesh::GetExportValue(int type, unsigned char* found)
{
    if (found != 0) {
        *found = 0;
    }
    if (type == 0x24) {
        return &this->field1D0;
    }
    return ObjectNode::GetExportValue(type, found);
}

}
