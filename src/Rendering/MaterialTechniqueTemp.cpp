#include "../../include/Graphics/MaterialTechniqueTemp.h"
int __cdecl _wcsicmp(const wchar_t*, const wchar_t*);
namespace Graphics {
class MaterialPassTemp {
public:
    virtual ~MaterialPassTemp();
    virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void* vf20();
};
class MaterialPass {
public:
    char pad0[0x34]; MaterialTechnique* unk34;
    void* SetVertexShaderName(const std::wstring& name);
};
class MaterialTechnique : public MaterialPass {
public:
    char pad1[8]; MaterialTechnique(); void AddPass(void* pass); void Validate();
};
}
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
        delete p;
    }
}

// From src/Rendering/0x0050BC10_Graphics_MaterialTechniqueTemp_Build.cpp
// FUNCTION: 0x0050BC10
void Graphics::MaterialTechniqueTemp::Build()
{
    unk34 = new MaterialTechnique();
    unk34->SetVertexShaderName(name);
    unsigned int count = passes.size();
    for (unsigned int i = 0; i < count; ++i) {
        MaterialPassTemp* e = passes.at(i);
        unk34->AddPass(e->vf20());
        delete e;
    }
    passes.VectorClear(0);
    unk34->Validate();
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

