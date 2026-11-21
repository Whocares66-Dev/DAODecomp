#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template<class T>
struct ECDynArray {
    void operator=(void* src);
};
}

namespace Math {

}

template<class K, class V> struct Map {
    V& operator[](const K& key);
};

namespace Graphics {
struct MaterialParameterNames {
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(void* name);
};

struct MaterialObject {
    char pad0[0x90];
    Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > vector4ArrayDefaults;
    void SetVector4ArrayParameter(void* name, void* array);
};
}

// FUNCTION: 0x00502770
void Graphics::MaterialObject::SetVector4ArrayParameter(void* name, void* array)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = (void*)names->GetOrAddId(name);
    vector4ArrayDefaults[(unsigned int&)name].operator=(array);
}
