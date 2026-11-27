#include "Graphics/MaterialTextureParam.h"

#include "Graphics/Texture.h"
#include "Multithreading/SynchSafePointer.h"

namespace Graphics {

// VC8 sees the real base method here and keeps the first output pointer in edx across the call.
__declspec(noinline) void MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}

// FUNCTION: 0x0050F7E0
bool MaterialTextureParam::Apply(void* vs, void* ps, void* unknown, void* driver)
{
    if (texture != 0) {
        texture->BindToStage(samplerIndex, driver);
        return true;
    }
    return false;
}

// FUNCTION: 0x0050F870
void MaterialTextureParam::GetMemoryFootprint(int* own, int* children)
{
    int baseOwn;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseOwn, &baseChildren);
    *own += baseOwn + static_cast<int>(sizeof(MaterialTextureParam));
    *children += baseChildren;
}

// FUNCTION: 0x0050F8F0
void MaterialTextureParam::SetValue(const void* data, unsigned int bytes, void* pass)
{
    typedef Multithreading::SynchSafePointer<Texture> TexturePointer;
    texture = static_cast<TexturePointer*>(const_cast<void*>(data))->Get();
}

// FUNCTION: 0x005105B0
unsigned short MaterialTextureParam::GetSamplerIndex()
{
    return samplerIndex;
}

// FUNCTION: 0x005105C0
void MaterialTextureParam::SetSamplerIndex(unsigned short index)
{
    samplerIndex = index;
}

// FUNCTION: 0x005105D0
MaterialTextureParam::MaterialTextureParam(unsigned short stage, const ECBase::ECString& name,
                                           const ECBase::PoolCharString& samplerName, int usage)
    : MaterialParam(usage), samplerIndex(stage), samplerName(samplerName)
{
    SetName(const_cast<ECBase::ECString*>(&name));
}

// FUNCTION: 0x00510660
MaterialTextureParam* MaterialTextureParam::Create(const ECBase::ECString* name,
                                                    const ECBase::PoolCharString* samplerName,
                                                    unsigned short stage)
{
    return new MaterialTextureParam(stage, *name, *samplerName, 0);
}

}
