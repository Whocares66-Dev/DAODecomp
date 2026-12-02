#include "Graphics/Material.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
// The verified empty destructor is inline at this call site in the executable.

// the exe calls push_back out of line (0x0049D170, one folded body for 4-byte
// elements)
namespace std
{
template <> void vector<Graphics::MaterialSemantic *>::push_back(Graphics::MaterialSemantic *const &value);
}

__forceinline bool validateMaterial(Graphics::Material *m)
{
    int count = m->semantics.size();
    if (count == 0)
        m->isValid = false;
    if (m->defaultSemantic == 0)
        m->isValid = false;
    if (m->isValid)
    {
        unsigned int n = m->semantics.size();
        bool r = false;
        while (n != 0)
        {
            --n;
            if (!(*m->semantics.GetOrDefault(n))->IsValid())
                m->isValid = false;
            else
                r = true;
        }
        m->isValid = r;
        return r;
    }
    return *(volatile bool *)&m->isValid;
}

int Graphics::Material::s_nextSerial;

// FUNCTION: 0x00503110
bool Graphics::Material::SetDefaultSemantic(MaterialSemantic *semantic)
{
    defaultSemantic = semantic;
    return true;
}

ECBase::ECString Graphics::Material::s_defaultSemanticName(L"Default");
