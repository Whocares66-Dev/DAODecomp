#include <new>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)

namespace Math {

}

#include <map>
#include "Graphics/MaterialParameterNames.h"


namespace Graphics {

struct MaterialObject {
    char pad0[0xB0];
    std::map<unsigned int, Math::VectorUA4f> vector4Defaults;
    void SetVector4Parameter(void* name, void* vector);
};
}

// FUNCTION: 0x005015D0
void Graphics::MaterialObject::SetVector4Parameter(void* name, void* vector)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = (void*)names->GetOrAddId(name);
    vector4Defaults[*(unsigned int*)&name].Math::VectorUA4f::VectorUA4f(vector);
}
