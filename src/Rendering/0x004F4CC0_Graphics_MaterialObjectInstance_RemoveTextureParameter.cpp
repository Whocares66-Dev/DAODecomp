#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialParameterNames.h"

// FUNCTION: 0x004F4CC0
void Graphics::MaterialObjectInstance::RemoveTextureParameter(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->FindId(name);
    if (textureParameters.find(id) != textureParameters.end())
        textureParameters.erase(id);
}
