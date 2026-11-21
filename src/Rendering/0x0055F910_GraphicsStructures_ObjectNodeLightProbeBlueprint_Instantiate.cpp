#include <intrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unkC;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& checked(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if (first == 0 || i >= size()) return s_default; return checked(i); }
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint;
class Object;

class ObjectNode {
public:
    virtual ~ObjectNode();
    char pad0[0x178 - 4];
    unsigned char instantiated;
    char pad179[0x180 - 0x179];
    void AddChild(ObjectNode* child);
};

class ILight { public: virtual ~ILight(); };
class ObjectNodeLight : public ObjectNode, public ILight { public: char pad184[0x196 - 0x184]; unsigned char useVariationTint; };
class ObjectNodeLightProbe : public ObjectNodeLight {};

class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    char pad0[0xF8 - 4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual ObjectNode* Instantiate(void** cursor, void* aux, Object* owner, void* crustTarget, void* objectBlueprint, void* arg6) = 0;
    virtual void GetNodeSize() = 0;
    virtual int GetTreeSize(int arg);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode() = 0;
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(void* names);
    virtual unsigned char GetUseVariationTint();
    void InitNode(Object* owner, void* a, void* node, void* b);
};

class Object {
public:
    void AddLightNode(ILight* lightInterface);
};

class ObjectNodeLightProbeBlueprint : public ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeLightProbeBlueprint();
    virtual ObjectNode* Instantiate(void** cursor, void* aux, Object* owner, void* crustTarget, void* objectBlueprint, void* arg6);
    static void* __cdecl ConstructNode(void* memory, Object* owner, void* blueprint);
};
}

// FUNCTION: 0x0055F910
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeLightProbeBlueprint::Instantiate(void** cursor, void* aux, Object* owner, void* crustTarget, void* objectBlueprint, void* arg6)
{
    ObjectNodeLightProbe* node = (ObjectNodeLightProbe*)ConstructNode(*cursor, owner, this);
    *cursor = (char*)*cursor + 0x1a0;
    InitNode(owner, aux, node, arg6);
    node->instantiated = 1;
    node->useVariationTint = GetUseVariationTint();
    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNodeBlueprint* child = children[i];
        ObjectNode* c = (ObjectNode*)child->Instantiate(cursor, aux, owner, crustTarget, objectBlueprint, arg6);
        if (c != 0) {
            _ReadWriteBarrier();
            node->AddChild(c);
        }
    }
    _ReadWriteBarrier();
    ObjectNodeLightProbe* result = node;
    owner->AddLightNode(&static_cast<ILight&>(*result));
    return result;
}
