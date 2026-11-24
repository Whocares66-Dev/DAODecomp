#include "Graphics/MaterialTechniqueTemp.h"
#include "Graphics/MaterialPassTemp.h"
#include "Graphics/MaterialTechnique.h"

int __cdecl _wcsicmp(const wchar_t*, const wchar_t*);

// the exe calls push_back out of line (0x0049D170, one folded body for 4-byte elements)
namespace std {
template<> void vector<Graphics::MaterialPassTemp*>::push_back(Graphics::MaterialPassTemp* const& value);
}

class Core {
public:
    void VectorClear(char clear);  // 0x0086B9A0 (folded)
};

// FUNCTION: 0x00508FD0
void Graphics::MaterialTechniqueTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetName(ECBase::ECString(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}

// FUNCTION: 0x0050B8C0
Graphics::MaterialTechniqueTemp::~MaterialTechniqueTemp()
{
    unsigned int n = passes.size();
    for (unsigned int i = 0; i < n; ++i) {
        delete passes[i];
    }
}

// FUNCTION: 0x0050BC10
void Graphics::MaterialTechniqueTemp::Build()
{
    technique = new MaterialTechnique();
    // the technique's name setter is folded with MaterialPass::SetVertexShaderName (0x00503980); MaterialTechnique.h
    // still declares the strings as std::wstring (the exe's are ECStrings, same layout)
    reinterpret_cast<MaterialPass*>(technique)->SetVertexShaderName(reinterpret_cast<const std::wstring&>(name));
    unsigned int count = passes.size();
    for (unsigned int i = 0; i < count; ++i) {
        MaterialPassTemp* e = passes[i];
        technique->AddPass(e->GetPass());
        delete e;
    }
    ((Core*)&passes)->VectorClear(0);
    technique->Validate();
}

// FUNCTION: 0x0050C100
Graphics::MaterialTechniqueTemp::MaterialTechniqueTemp() : MaterialBuilderTemp(8), passes(0)
{
    technique = 0;
}

// FUNCTION: 0x0050C3D0
void Graphics::MaterialTechniqueTemp::AddPass(unsigned int child)
{
    passes.push_back(reinterpret_cast<MaterialPassTemp* const&>(child));
}
