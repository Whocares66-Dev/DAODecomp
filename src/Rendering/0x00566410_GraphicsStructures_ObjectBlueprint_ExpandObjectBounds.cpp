// Candidate for 0x00566410 GraphicsStructures::ObjectBlueprint::ExpandObjectBounds.
#include <xmmintrin.h>

namespace GraphicsStructures { class Mesh; }

namespace Multithreading {
template<class T> struct SynchSafePointer {
    T* target;
    int unk4;
};
}
typedef Multithreading::SynchSafePointer<GraphicsStructures::Mesh> MeshPointer;

extern MeshPointer DAT_00c31c1c;

void __cdecl _invalid_parameter_noinfo();

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

namespace ECBase {
template<class T> struct ECDynArray;
template<> struct ECDynArray<MeshPointer> {
    typedef MeshPointer T;
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const {
        if (first == 0) return 0;
        return unsigned(last - first);
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) {
            if (!(i < size())) _invalid_parameter_noinfo();
            return first[i];
        }
        return DAT_00c31c1c;
    }
};
}
namespace GraphicsStructures {
class ObjectNode;
class ObjectBlueprint;
class Object {
public:
    int pad0[0x58 / 4];
    ObjectNode* rootNode;
    int pad5C[(0x140 - 0x5c) / 4];
    __m128 boundsMin;
    __m128 boundsMax;
};

class ObjectNodeBlueprint {
public:
    bool UpdateNodeTree(ObjectNode* root, void* placement, void* object, void* blueprint, void* reader);
};

class ObjectBlueprint {
public:
    char pad0[0x34];
    ECBase::ECDynArray<MeshPointer> meshes;
    ObjectNodeBlueprint* rootNodeBlueprint; // +0x44
    unsigned int readerWord;         // +0x48
    char pad1[0xe0 - 0x4c];
    Math::Vector4f boxMin;           // +0xe0
    Math::Vector4f boxMax;           // +0xf0
    bool ExpandObjectBounds(Object* object, void* placement);
};
}

// FUNCTION: 0x00566410
bool GraphicsStructures::ObjectBlueprint::ExpandObjectBounds(Object* object, void* placement)
{
    if (meshes.size() > 0) {
        if (meshes[0].target) (void)meshes[0];
        if (meshes[0].target) (void)meshes[0];
    }
    ObjectNode* objectRoot = object->rootNode;
    void* reader = reinterpret_cast<void*>(readerWord);
    ObjectNodeBlueprint* root = rootNodeBlueprint;
    bool result = root->UpdateNodeTree(objectRoot, placement, object, this, reader);

    float f1 = boxMin.w != 0.0f ? 1.0f / boxMin.w : 1.0f;
    Math::Vector4f v;
    v.x = boxMin.x * f1;
    v.y = boxMin.y * f1;
    v.z = boxMin.z * f1;
    __m128* lo = &object->boundsMin;
    _mm_store_ps((float*)lo, _mm_min_ps(*lo, _mm_load_ps(&v.x)));

    float f2 = boxMax.w != 0.0f ? 1.0f / boxMax.w : 1.0f;
    Math::Vector4f u;
    u.x = boxMax.x * f2;
    u.y = boxMax.y * f2;
    u.z = boxMax.z * f2;
    __m128* hi = &object->boundsMax;
    *hi = _mm_max_ps(*hi, *(__m128*)&u);
    return result;
}
