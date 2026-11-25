#include "Graphics/IRenderableNode.h"
#include "Graphics/MaterialObjectInstance.h"


// FUNCTION: 0x00559F50
unsigned char Graphics::IRenderableNode::SetFloatParameter(void* name, float value)
{
    Graphics::MaterialObjectInstance* obj = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (obj != 0) {
        obj->SetFloatParameter(name, &value, false);
        return 1;
    }
    return 0;
}
