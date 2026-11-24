#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"

// FUNCTION: 0x004FE940
void Graphics::MaterialObject::SetSemantic(void* sem) { if (sem != 0) semantic = (unsigned int)sem; }
