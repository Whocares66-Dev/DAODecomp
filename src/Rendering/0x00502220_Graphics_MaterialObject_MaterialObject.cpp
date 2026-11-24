#include "Graphics/MaterialObject.h"
#include "Math/Float4.h"

// FUNCTION: 0x00502220
Graphics::MaterialObject::MaterialObject(void* resource_context)
 : handle(0), field14(0), field18(-1), textureDefaults(0),
 vector4ArrayDefaults(ECBase::ECDynArray<Math::Float4>(0)), vector4Defaults(Math::Float4()), declaredTextures(0)
{
 materialId = (unsigned)resource_context;
 handle = (int*)0;
 field10 = 1;
 serial = s_nextId;
 ++s_nextId;
 ++s_instanceCount;
}
