#include "Graphics/MaterialTemp.h"
#include "Graphics/MaterialSemanticTemp.h"
#include "Graphics/Material.h"

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

// the exe calls push_back out of line (0x0049D170, one folded body for 4-byte elements)
namespace std {
template<> void vector<Graphics::MaterialSemanticTemp*>::push_back(Graphics::MaterialSemanticTemp* const& value);
}

class Core {
public:
    void VectorClear(char clear);  // 0x0086B9A0 (folded)
};

// FUNCTION: 0x00508D60
void Graphics::MaterialTemp::ReadAttributes(const wchar_t** attributes)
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

// FUNCTION: 0x0050B2E0
void Graphics::MaterialTemp::Build()
{
    unsigned i;
    unsigned count;
    Material* o = handle.Get();
    o->SetName(name);
    count = semantics.size();
    for (i = 0; i < count; ++i) {
        MaterialSemantic* r = semantics[i]->GetSemantic();
        Material* o2 = handle.Get();
        o2->AddSemantic(r);
    }
}

// FUNCTION: 0x0050C170
void Graphics::MaterialTemp::AddSemantic(unsigned int child)
{
    if (child != 0) {
        semantics.push_back(reinterpret_cast<MaterialSemanticTemp* const&>(child));
    }
}

// FUNCTION: 0x0050C190
Graphics::MaterialTemp::~MaterialTemp()
{
    unsigned int i = semantics.size();
    while (i != 0) {
        --i;
        delete semantics[i];
        semantics[i] = 0;
    }
    ((Core*)&semantics)->VectorClear(0);
}

// FUNCTION: 0x0050C280
void Graphics::MaterialTemp::SetName(const ECBase::ECString& n)
{
    name = n;
}

// FUNCTION: 0x0050CFC0
Graphics::MaterialTemp::MaterialTemp(Multithreading::SynchSafePointer<Material> material)
    : MaterialBuilderTemp(1), semantics(0), name(), handle(0)
{
    handle = material;
}

// FUNCTION: 0x0050D070
Multithreading::SynchSafePointer<Graphics::Material> Graphics::MaterialTemp::GetMaterial()
{
    return handle;
}
