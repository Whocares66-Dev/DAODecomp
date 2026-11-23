#include <xstring>
namespace std {
template<> basic_string<char>& basic_string<char>::assign(const basic_string<char>&, size_type, size_type);
}
#include "../../include/Graphics/MaterialArtTexture.h"

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

namespace Graphics {
class MaterialParameterNames {
public:
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(void* name);
void* GetName(unsigned int id);
};
}

__declspec(noinline) Graphics::MaterialArtParameter::MaterialArtParameter()
{
    unk4 = false;
    unk8 = 0;
    unkC = true;
}



static __forceinline const std::string& SamplerString(const Graphics::SamplerText& text) {
    return reinterpret_cast<const std::string&>(text);
}

struct ECNameKey {
    Graphics::SamplerText FUN_004C3AE0();
};

// From src/Rendering/0x0050F0C0_Graphics_MaterialArtTexture_SetStage.cpp
// FUNCTION: 0x0050F0C0
void Graphics::MaterialArtTexture::SetStage(unsigned short stage)
{
    this->stage = stage;
}

// From src/Rendering/0x0050F0D0_Graphics_MaterialArtTexture_SetDefault.cpp
// FUNCTION: 0x0050F0D0
void Graphics::MaterialArtTexture::SetDefault(void* textureName)
{
    if ((int)this->unk30 == Graphics::MaterialArtTexture::s_invalidId) {
        Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
        this->unk30 = names->GetOrAddId(textureName);
        this->flag4 = true;
    }
}

// From src/Rendering/0x0050F100_Graphics_MaterialArtTexture_GetDefaultName.cpp
// FUNCTION: 0x0050F100
void* Graphics::MaterialArtTexture::GetDefaultName()
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    return names->GetName(this->unk30);
}

// From src/Rendering/0x0050F120_Graphics_MaterialArtTexture_GetStage.cpp
// FUNCTION: 0x0050F120
unsigned short Graphics::MaterialArtTexture::GetStage()
{
    return unk10;
}

// From src/Rendering/0x0050F130_Graphics_MaterialArtTexture_HasSameStage.cpp
// FUNCTION: 0x0050F130
int Graphics::MaterialArtTexture::HasSameStage(void* other)
{
    if (this->stage != 0xffff && this->stage == ((Graphics::MaterialArtTexture*)other)->stage) {
        return 1;
    }
    return 0;
}

// From src/Rendering/0x0050F160_Graphics_MaterialArtTexture_GetMemoryFootprint.cpp
// FUNCTION: 0x0050F160
void Graphics::MaterialArtTexture::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own += 0x34;
}

// From src/Rendering/0x0050F320_Graphics_MaterialArtTexture_MaterialArtTexture.cpp
// FUNCTION: 0x0050F320
Graphics::MaterialArtTexture::MaterialArtTexture()
{
    unk10 = 0xffff;
    samplerName.unk28 = 0;
    samplerName.unk2c = 0xf;
    samplerName.unk18 = 0;
    unk30 = s_invalidId;
}

// From src/Rendering/0x0050F350_Graphics_MaterialArtTexture_MaterialArtTexture.cpp
// FUNCTION: 0x0050F350
Graphics::MaterialArtTexture::~MaterialArtTexture()
{
}

// From src/Rendering/0x0050F3B0_Graphics_MaterialArtTexture_SetSamplerName.cpp
// FUNCTION: 0x0050F3B0
void Graphics::MaterialArtTexture::SetSamplerName(void* name)
{
    reinterpret_cast<std::string&>(samplerName).assign(SamplerString(((ECNameKey*)name)->FUN_004C3AE0()), 0, 0xffffffff);
}


