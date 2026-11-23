#include "ECBase/ECString.h"
#include "Graphics/IMemoryFootprint.h"
namespace GraphicsStructures {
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

class ObjectNode;
// This translation unit uses the engine pool string family for node names.
class Dependency : public Graphics::IMemoryFootprint {
public:
    Object* target;
    ObjectNode* targetNode;
    ECBase::ECString targetNodeName;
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
    void Initialize(void* target, void* node, const ECBase::ECString* nodeName);
    void Clear();
    bool IsBoundToNode(void* node);
    void Forget();
    void Detach();
};
}

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

extern const wchar_t DAT_00adef14;

// From src/Rendering/0x00542CE0_GraphicsStructures_Dependency_Dependency.cpp
// FUNCTION: 0x00542CE0
GraphicsStructures::Dependency::Dependency() : target(0), targetNode(0)
{
    this->appliedThisFrame = false;
}

// From src/Rendering/0x00542D40_GraphicsStructures_Dependency_Dependency.cpp
// FUNCTION: 0x00542D40
GraphicsStructures::Dependency::~Dependency()
{
    if (this->target)
        this->target->vf88(this);
}

// From src/Rendering/0x00568BB0_GraphicsStructures_Dependency_Initialize.cpp
// FUNCTION: 0x00568BB0
void GraphicsStructures::Dependency::Initialize(void* target, void* node, const ECBase::ECString* nodeName)
{
    if (this->target && this->target != (Object*)target)
        this->target->vf88(this);
    if (target)
        ((Object*)target)->vf84(this);
    this->target = (Object*)target;
    this->targetNode = (ObjectNode*)node;
    this->targetNodeName = *nodeName;
}

// From src/Rendering/0x00568C00_GraphicsStructures_Dependency_Clear.cpp
// FUNCTION: 0x00568C00
void GraphicsStructures::Dependency::Clear()
{
    this->target = 0;
    this->targetNode = 0;
    this->targetNodeName.Assign(&DAT_00adef14);
}

// From src/Rendering/0x00568C20_GraphicsStructures_Dependency_IsBoundToNode.cpp
// FUNCTION: 0x00568C20
bool GraphicsStructures::Dependency::IsBoundToNode(void* node)
{
    return (void*)this->targetNode == node;
}

// From src/Rendering/0x00568C30_GraphicsStructures_Dependency_Forget.cpp
// FUNCTION: 0x00568C30
void GraphicsStructures::Dependency::Forget()
{
    this->targetNode = 0;
    this->target = 0;
}

// From src/Rendering/0x00568C40_GraphicsStructures_Dependency_SetTarget.cpp
// FUNCTION: 0x00568C40
void GraphicsStructures::Dependency::SetTarget(void* target)
{
    this->target = (Object*)target;
    if (target != 0) {
        int r = ((Object*)target)->vf10(&this->targetNodeName);
        if (r != 0) {
            this->targetNode = (ObjectNode*)r;
        }
    }
}

// From src/Rendering/0x00568D90_GraphicsStructures_Dependency_Detach.cpp
// FUNCTION: 0x00568D90
void GraphicsStructures::Dependency::Detach()
{
    if (this->target != 0) {
        this->target->vf88(this);
    }
    this->Clear();
}
