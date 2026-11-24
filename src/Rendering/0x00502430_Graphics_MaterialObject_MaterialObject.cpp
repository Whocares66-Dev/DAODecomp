#include "Graphics/MaterialObject.h"

int Graphics::MaterialObject::s_instanceCount;

// FUNCTION: 0x00502430
Graphics::MaterialObject::~MaterialObject()
{
    ClearParameters();
    --s_instanceCount;
}
