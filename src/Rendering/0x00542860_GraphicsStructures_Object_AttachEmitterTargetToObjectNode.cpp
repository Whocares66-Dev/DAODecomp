#include "GraphicsStructures/Object.h"

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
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
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual Object* GetObject(unsigned int handle);
};
}

// FUNCTION: 0x00542860
bool GraphicsStructures::Object::AttachEmitterTargetToObjectNode(const ECBase::ECString* emitterNodeName, unsigned int targetHandle, const ECBase::ECString* targetNodeName)
{
    GraphicsStructuresManager* manager = GraphicsStructuresManager::Get();
    Object* target = manager->GetObject(targetHandle);
    if (target == 0) {
        return false;
    }
    ObjectNode* targetNode = target->FindNodeByName(targetNodeName);
    if (targetNode == 0) {
        return false;
    }
    return AttachEmitterTargetToObjectNode(emitterNodeName, target, targetNode);
}