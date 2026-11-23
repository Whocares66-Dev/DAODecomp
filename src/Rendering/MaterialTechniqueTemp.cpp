#include "../../include/Graphics/MaterialTechniqueTemp.h"
namespace PassHeader {
#pragma push_macro("DAO_DECL_WSTRING")
#undef DAO_DECL_WSTRING
#pragma push_macro("DAO_DECL_VECTOR")
#undef DAO_DECL_VECTOR
#pragma push_macro("DAO_DECL_TREENODE")
#undef DAO_DECL_TREENODE
#pragma push_macro("DAO_DECL__TREE")
#undef DAO_DECL__TREE
#pragma push_macro("DAO_DECL_ECSTRING")
#undef DAO_DECL_ECSTRING
#pragma push_macro("DAO_DECL_ECDYNARRAY")
#undef DAO_DECL_ECDYNARRAY
#pragma push_macro("DAO_DECL_MATERIALBUILDERTEMP")
#undef DAO_DECL_MATERIALBUILDERTEMP
#pragma push_macro("DAO_DECL_MATERIALARTPARAMETER")
#undef DAO_DECL_MATERIALARTPARAMETER
#pragma push_macro("DAO_DECL_MATERIALPARAM")
#undef DAO_DECL_MATERIALPARAM
#pragma push_macro("DAO_DECL_MATERIALPASS")
#undef DAO_DECL_MATERIALPASS
#pragma push_macro("DAO_DECL_MATERIALEFFECTPASS")
#undef DAO_DECL_MATERIALEFFECTPASS
#pragma push_macro("DAO_DECL_TREEITER")
#undef DAO_DECL_TREEITER
#pragma push_macro("DAO_DECL_TREEPOSITION")
#undef DAO_DECL_TREEPOSITION
#pragma push_macro("DAO_DECL_FINDRESULT")
#undef DAO_DECL_FINDRESULT
#pragma push_macro("DAO_DECL_INS")
#undef DAO_DECL_INS
#pragma push_macro("DAO_DECL_PARAMPAIR")
#undef DAO_DECL_PARAMPAIR
#pragma push_macro("DAO_DECL_INSERTRESULT")
#undef DAO_DECL_INSERTRESULT
#pragma push_macro("DAO_DECL_MAP")
#undef DAO_DECL_MAP
#pragma push_macro("DAO_DECL_MATERIALPASSTEMP")
#undef DAO_DECL_MATERIALPASSTEMP
#include "Graphics/MaterialPassTemp.h"
#pragma pop_macro("DAO_DECL_MATERIALPASSTEMP")
#pragma pop_macro("DAO_DECL_MAP")
#pragma pop_macro("DAO_DECL_INSERTRESULT")
#pragma pop_macro("DAO_DECL_PARAMPAIR")
#pragma pop_macro("DAO_DECL_INS")
#pragma pop_macro("DAO_DECL_FINDRESULT")
#pragma pop_macro("DAO_DECL_TREEPOSITION")
#pragma pop_macro("DAO_DECL_TREEITER")
#pragma pop_macro("DAO_DECL_MATERIALEFFECTPASS")
#pragma pop_macro("DAO_DECL_MATERIALPASS")
#pragma pop_macro("DAO_DECL_MATERIALPARAM")
#pragma pop_macro("DAO_DECL_MATERIALARTPARAMETER")
#pragma pop_macro("DAO_DECL_MATERIALBUILDERTEMP")
#pragma pop_macro("DAO_DECL_ECDYNARRAY")
#pragma pop_macro("DAO_DECL_ECSTRING")
#pragma pop_macro("DAO_DECL__TREE")
#pragma pop_macro("DAO_DECL_TREENODE")
#pragma pop_macro("DAO_DECL_VECTOR")
#pragma pop_macro("DAO_DECL_WSTRING")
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

