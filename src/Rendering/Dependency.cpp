#include "PCH/GraphicsPCH.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/Object.h"

// From src/Rendering/0x00568BB0_GraphicsStructures_Dependency_Initialize.cpp
// FUNCTION: 0x00568BB0
void GraphicsStructures::Dependency::Initialize(Object *target, ObjectNode *node, const ECBase::ECString *nodeName)
{
    if (this->target && this->target != target)
        this->target->RemoveDependent(this);
    if (target)
        target->AddDependent(this);
    this->target = target;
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
bool GraphicsStructures::Dependency::IsBoundToNode(ObjectNode *node)
{
    return this->targetNode == node;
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
void GraphicsStructures::Dependency::SetTarget(Object *target)
{
    this->target = target;
    if (target != 0)
    {
        ObjectNode *r = target->FindNodeByName(&this->targetNodeName);
        if (r != 0)
        {
            this->targetNode = r;
        }
    }
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GraphicsStructures::Dependency::IsAttachment()
{
    return 0;
}
