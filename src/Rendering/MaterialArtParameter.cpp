#include "../../include/Graphics/MaterialArtParameter.h"

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

namespace Graphics {
class MaterialParameterNames {
public:
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(void* name);
void* GetName(unsigned int id);
};
}

// From src/Rendering/0x0050F070_Graphics_MaterialArtParameter_SetName.cpp
// FUNCTION: 0x0050F070
void Graphics::MaterialArtParameter::SetName(void* name)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    this->nameId = names->GetOrAddId(name);
}

// From src/Rendering/0x0050F090_Graphics_MaterialArtParameter_GetName.cpp
// FUNCTION: 0x0050F090
void* Graphics::MaterialArtParameter::GetName()
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    return names->GetName(this->nameId);
}

// From src/Rendering/0x0050F250_Graphics_MaterialArtParameter_MaterialArtParameter.cpp
// FUNCTION: 0x0050F250
Graphics::MaterialArtParameter::MaterialArtParameter()
{
    unk4 = false;
    nameId = 0;
    valid = true;
}

// From src/Rendering/0x0050F2A0_Graphics_MaterialArtParameter_Validate.cpp
// FUNCTION: 0x0050F2A0
bool Graphics::MaterialArtParameter::Validate()
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    void* info = names->GetName(this->nameId);
    if (*(int*)((char*)info + 0x14) == 0) {
        this->valid = false;
    }
    return this->valid;
}

