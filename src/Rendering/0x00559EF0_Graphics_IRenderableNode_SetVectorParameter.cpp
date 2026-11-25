#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"


// FUNCTION: 0x00559EF0
unsigned char Graphics::IRenderableNode::SetVectorParameter(void* name, void* value)
{
    Graphics::MaterialObjectInstance* inst = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (inst != 0) {
        inst->SetParameter(name, value, 0);
        return 1;
    }
    return 0;
}
