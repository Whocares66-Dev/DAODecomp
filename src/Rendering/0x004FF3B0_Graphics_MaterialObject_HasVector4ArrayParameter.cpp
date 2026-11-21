#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace Math {

}

namespace ECBase {
template <class T> struct ECDynArray {
    char pad[0x10];
};
}

struct FindResult {
    char pad[8];
    bool flag;
};

template <class K, class V> struct Map {
    FindResult* Find(void* result, K* key);
};

namespace Graphics {
struct MaterialParameterNames {
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(void* name);
};
struct MaterialObject {
    char pad0[0x90];
    Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > vector4ArrayDefaults;
    bool HasVector4ArrayParameter(void* name);
};
}

// FUNCTION: 0x004FF3B0
bool Graphics::MaterialObject::HasVector4ArrayParameter(void* name)
{
    int result[3];
    unsigned int id = Graphics::MaterialParameterNames::Get()->GetOrAddId(name);
    FindResult* p = vector4ArrayDefaults.Find(result, &id);
    return p->flag;
}
