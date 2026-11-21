#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {

}

template<class K, class V>
struct Map {
    void* Find(void* result, unsigned int* key);
};

namespace Graphics {
struct MaterialParameterNames {
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(void* name);
};

struct MaterialObject {
    char pad0[0xb0];
    Map<unsigned int, Math::VectorUA4f> vector4Defaults;
    bool HasVector4Parameter(void* name);
};
}

// FUNCTION: 0x004FF370
bool Graphics::MaterialObject::HasVector4Parameter(void* name)
{
    int local_c[3];
    void* arg = name;
    unsigned int id = MaterialParameterNames::Get()->GetOrAddId(arg);
    unsigned int key = id;
    void* p = vector4Defaults.Find(local_c, &key);
    return *((bool*)p + 8);
}
