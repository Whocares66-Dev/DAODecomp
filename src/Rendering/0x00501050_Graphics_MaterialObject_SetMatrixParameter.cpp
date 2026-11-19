#include <xmmintrin.h>

void* __cdecl operator_new(unsigned int size);
void __cdecl operator_delete(void* p);

namespace Core {
struct Iter { int pad[3]; };
template<class K, class V> struct Map {
    V* TryFind(Iter* it, const K* key);
    V& operator[](const K* key);
};
}

namespace Graphics {
struct MaterialParameterNames {
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(void* name);
};

struct MaterialObject {
    char pad0[0xf8];
    Core::Map<unsigned int, void*> matrixDefaults;
    void SetMatrixParameter(void* name, void* matrix);
};
}

// FUNCTION: 0x00501050
void Graphics::MaterialObject::SetMatrixParameter(void* name, void* matrix)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Core::Iter it;
    void** found = (void**)matrixDefaults.TryFind(&it, &id);
    if (*((char*)found + 8) != 0) {
        void* old = matrixDefaults.operator[](&id);
        operator_delete(old);
    }
    void* block = operator_new(0x40);
    void* p;
    if (block != 0) {
        __m128* src = (__m128*)matrix;
        __m128* dst = (__m128*)block;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        p = block;
    } else {
        p = 0;
    }
    void*& out = matrixDefaults.operator[](&id);
    out = p;
}
