#include "ECBase/ECString.h"
#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/Object.h"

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
        this->target->RemoveDependent(this);
}

// From src/Rendering/0x00568BB0_GraphicsStructures_Dependency_Initialize.cpp
// FUNCTION: 0x00568BB0
void GraphicsStructures::Dependency::Initialize(void *target, void *node, const ECBase::ECString *nodeName)
{
    if (this->target && this->target != (Object *)target)
        this->target->RemoveDependent(this);
    if (target)
        ((Object *)target)->AddDependent(this);
    this->target = (Object *)target;
    this->targetNode = (ObjectNode *)node;
    this->targetNodeName = *nodeName;
}

// From src/Rendering/0x00568C00_GraphicsStructures_Dependency_Clear.cpp
// FUNCTION: 0x00568C00
void GraphicsStructures::Dependency::Clear()
{
    this->target = 0;
    this->targetNode = 0;
    this->targetNodeName.Assign(L"");
}

// From src/Rendering/0x00568C20_GraphicsStructures_Dependency_IsBoundToNode.cpp
// FUNCTION: 0x00568C20
bool GraphicsStructures::Dependency::IsBoundToNode(void *node)
{
    return (void *)this->targetNode == node;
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
void GraphicsStructures::Dependency::SetTarget(void *target)
{
    this->target = (Object *)target;
    if (target != 0)
    {
        ObjectNode *r = ((Object *)target)->FindNodeByName(&this->targetNodeName);
        if (r != 0)
        {
            this->targetNode = r;
        }
    }
}

// From src/Rendering/0x00568D90_GraphicsStructures_Dependency_Detach.cpp
// FUNCTION: 0x00568D90
void GraphicsStructures::Dependency::Detach()
{
    if (this->target != 0)
    {
        this->target->RemoveDependent(this);
    }
    this->Clear();
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GraphicsStructures::Dependency::IsAttachment()
{
    return 0;
}
