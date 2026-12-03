#include "Graphics/MaterialParamVector4ArrayRef.h"
#include "Graphics/MaterialParameterBlock.h"

// From
// src/Rendering/0x00510090_Graphics_MaterialParamVector4ArrayRef_SetValue.cpp
// FUNCTION: 0x00510090
void Graphics::MaterialParamVector4ArrayRef::SetValue(const void *data, unsigned int size, void *block)
{
    ((Graphics::MaterialParameterBlock *)block)->WriteParameter(this, (void *)data, size);
}

// From
// src/Rendering/0x00510190_Graphics_MaterialParamVector4ArrayRef_Create.cpp
// FUNCTION: 0x00510190
void *Graphics::MaterialParamVector4ArrayRef::Create(const void *name)
{
    return new MaterialParamVector4ArrayRef(name);
}

int Graphics::MaterialParamVector4ArrayRef::GetType()
{
    return 3;
}

// the exe folds this trivial body with bytes b001c21000cc (0x00510020)
bool Graphics::MaterialParamVector4ArrayRef::Apply(void *,void *,void *,void *)
{
    return 1;
}
