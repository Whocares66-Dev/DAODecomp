#include "../../include/Graphics/MaterialTechniqueTemp.h"
namespace PassHeader {
#include "Graphics/MaterialPassTemp.h"
}
namespace TechniqueHeader {
#include "Graphics/MaterialTechnique.h"
}
int __cdecl _wcsicmp(const wchar_t*, const wchar_t*);
// From src/Rendering/0x00508FD0_Graphics_MaterialTechniqueTemp_ReadAttributes.cpp
// FUNCTION: 0x00508FD0
void Graphics::MaterialTechniqueTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetName(std::wstring(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// From src/Rendering/0x0050B8C0_Graphics_MaterialTechniqueTemp_MaterialTechniqueTemp.cpp
// FUNCTION: 0x0050B8C0
Graphics::MaterialTechniqueTemp::~MaterialTechniqueTemp()
{
    unsigned int n = passes.size();
    for (unsigned int i = 0; i < n; ++i) {
        Graphics::MaterialPassTemp* p = passes.at(i);
        delete reinterpret_cast<PassHeader::Graphics::MaterialPassTemp*>(p);
    }
}

// From src/Rendering/0x0050BC10_Graphics_MaterialTechniqueTemp_Build.cpp
// FUNCTION: 0x0050BC10
void Graphics::MaterialTechniqueTemp::Build()
{
    unk34 = reinterpret_cast<MaterialTechnique*>(new TechniqueHeader::Graphics::MaterialTechnique());
    reinterpret_cast<PassHeader::Graphics::MaterialPass*>(unk34)->SetVertexShaderName(reinterpret_cast<const PassHeader::std::wstring&>(name));
    unsigned int count = passes.size();
    for (unsigned int i = 0; i < count; ++i) {
        MaterialPassTemp* e = passes.at(i);
        reinterpret_cast<TechniqueHeader::Graphics::MaterialTechnique*>(unk34)->AddPass((*reinterpret_cast<TechniqueHeader::Graphics::MaterialPass* (__thiscall **)(void*)>(*reinterpret_cast<char**>(e) + 0x20))(e));
        delete reinterpret_cast<PassHeader::Graphics::MaterialPassTemp*>(e);
    }
    passes.VectorClear(0);
    reinterpret_cast<TechniqueHeader::Graphics::MaterialTechnique*>(unk34)->Validate();
}

// From src/Rendering/0x0050C100_Graphics_MaterialTechniqueTemp_MaterialTechniqueTemp.cpp
// FUNCTION: 0x0050C100
Graphics::MaterialTechniqueTemp::MaterialTechniqueTemp() : MaterialBuilderTemp(8), passes(0)
{
    unk34 = 0;
}

// From src/Rendering/0x0050C3D0_Graphics_MaterialTechniqueTemp_AddPass.cpp
// FUNCTION: 0x0050C3D0
void Graphics::MaterialTechniqueTemp::AddPass(unsigned int child)
{
    passes.push_back(child);
}

