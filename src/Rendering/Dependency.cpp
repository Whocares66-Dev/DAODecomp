#include "../../include/GraphicsStructures/Dependency.h"
// Dependency.h already declares a layout-compatible struct named std::wstring.
// Use a distinct typedef name for the standard library's basic_string here.
#define wstring StandardWideString
#include "ECBase/ECString.h"
#undef wstring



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
void GraphicsStructures::Dependency::Initialize(void* target, void* node, const std::wstring* nodeName)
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
    ((ECBase::ECString*)&this->targetNodeName)->Assign(&DAT_00adef14);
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
