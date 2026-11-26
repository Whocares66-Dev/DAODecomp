#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Math/Vector4f.h"
#include <xmmintrin.h>

namespace GraphicsStructures {
class ObjectNodeBlueprint;
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    int size() {
        return first == 0 ? 0 : (int)(last - first);
    }
    static T s_default;
    __forceinline T& operator[](unsigned i) { if (!(i < (unsigned)size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& At(unsigned i) { if (i < (unsigned)size()) return (*this)[i]; return s_default; }
};
}

namespace Graphics {

}

namespace GraphicsStructures {

class DrawBatchStandIn {
public:
    virtual ~DrawBatchStandIn();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38(void* collector);
};

class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Instantiate() = 0;
    virtual int GetNodeSize() = 0;
    virtual int GetTreeSize(int arg);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode();
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(void* names);
    virtual unsigned char GetUseVariationTint();
    virtual void CollectResourceFootprint(void* collector);
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();

    char pad0[0xfc - 0x4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    char pad1[0x120 - 0x104];
    void* drawBatch;
};

}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static int s_instance;
    int Get();
};
}

namespace GraphicsStructures {
void __stdcall ReplaceFirstMeshNode(void* objectIface, void* mesh);
}

typedef void* (__thiscall *GetNodeFn)(void* self);
typedef void (__thiscall *AttachFn)(void* self, void* mesh);
typedef void (__thiscall *SetFlagFn)(void* self, int flags);

namespace GraphicsStructures {
template<class T> class Array {
public:
    T* data;
    unsigned int size;
    unsigned int capacity;
    void SetCapacity(unsigned int n);
    void PushBack(void* value);
};
}

// From src/Rendering/0x00571570_GraphicsStructures_ObjectNodeBlueprint_GetTreeSize.cpp
// FUNCTION: 0x00571570
int GraphicsStructures::ObjectNodeBlueprint::GetTreeSize(int arg)
{
    int total = GetNodeSize();
    unsigned i = 0;
    while (i < (unsigned)children.size()) {
        total += children.At(i)->GetTreeSize(arg);
        ++i;
    }
    return total;
}

// From src/Rendering/0x00572500_GraphicsStructures_GraphicsStructuresManager_Get.cpp
// FUNCTION: 0x00572500
int GraphicsStructures::GraphicsStructuresManager::Get()
{
    return s_instance;
}

// From src/Rendering/0x005725D0_GraphicsStructures_ReplaceFirstMeshNode.cpp
// FUNCTION: 0x005725D0
void __stdcall GraphicsStructures::ReplaceFirstMeshNode(void* objectIface, void* mesh)
{
    void* node = ((GetNodeFn)(*(void***)objectIface)[0x64 / 4])(objectIface);
    if (node != 0) {
        void** nvt = *(void***)node;
        ((AttachFn)nvt[0x1c / 4])(node, mesh);
        ((SetFlagFn)(*(void***)objectIface)[0x9c / 4])(objectIface, 0x200);
    }
}

// From src/Rendering/0x00572830_GraphicsStructures_Array_PushBack.cpp
// FUNCTION: 0x00572830
void GraphicsStructures::Array<Math::Vector4f>::PushBack(void* value)
{
    if (size == capacity) {
        unsigned int cap = capacity;
        double d;
        if (cap != 0) {
            float f = (float)cap;
            d = f * 1.414f;
        } else {
            d = 16.0;
        }
        SetCapacity((unsigned int)d);
    }
    Math::Vector4f* p = data + size;
    size = size + 1;
    *(__m128*)p = *(__m128*)value;
}
