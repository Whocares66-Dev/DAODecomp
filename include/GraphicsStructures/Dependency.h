#pragma once
#include "Graphics/IMemoryFootprint.h"

// Existing partial-view callers rename these declarations with macros.
#if defined(Object) || defined(vf88) || defined(std) || defined(wstring) || defined(IMemoryFootprint)
namespace GraphicsStructures {
struct DependencyNodeName {
    int pad[7];
    DependencyNodeName();
    ~DependencyNodeName();
    DependencyNodeName& operator=(const DependencyNodeName& other);
};
}

namespace GraphicsStructures {
class ObjectNode;
class Object {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vf10(void* a);
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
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
    virtual void vf84(void* a);
    virtual void vf88(void* a);
};
#else
#include <string>
#include "Graphics/IMemoryFootprint.h"
namespace GraphicsStructures {
typedef std::wstring DependencyNodeName;
class ObjectNode;
class Object;
#endif
class Dependency : public Graphics::IMemoryFootprint {
public:
    Object* target;
    ObjectNode* targetNode;
    DependencyNodeName targetNodeName;
    bool appliedThisFrame;
    Object* owner;

    Dependency();
    virtual ~Dependency();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
    virtual void RemoveFromFollower(void* a) = 0;
    virtual void SetTarget(void* a);
    virtual void Update(void* a) = 0;
    virtual void vf14();
    virtual void vf18();
    virtual void OnAttached(void* a);
    virtual void OnDetached(void* a);
    void Initialize(void* target, void* node, const DependencyNodeName* nodeName);
    void Clear();
    bool IsBoundToNode(void* node);
    void Forget();
    void Detach();
};
}
