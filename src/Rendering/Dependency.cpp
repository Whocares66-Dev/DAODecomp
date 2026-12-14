#include "PCH/GraphicsPCH.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/Object.h"

// FUNCTION: 0x00568BB0
void GraphicsStructures::Dependency::Initialize(Object *target, ObjectNode *node, const ECBase::ECString *nodeName)
{
    if (this->target && this->target != target)
        this->target->RemoveDependent(this);
    if (target)
        target->AddDependent(this);
    this->target = target;
    this->targetNode = node;
    this->targetNodeName = *nodeName;
}

// FUNCTION: 0x00568C00
void GraphicsStructures::Dependency::Clear()
{
    this->target = 0;
    this->targetNode = 0;
    this->targetNodeName.Assign(L"");
}

// FUNCTION: 0x00568C20
bool GraphicsStructures::Dependency::IsBoundToNode(ObjectNode *node)
{
    return this->targetNode == node;
}

// FUNCTION: 0x00568C30
void GraphicsStructures::Dependency::Forget()
{
    this->targetNode = 0;
    this->target = 0;
}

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
