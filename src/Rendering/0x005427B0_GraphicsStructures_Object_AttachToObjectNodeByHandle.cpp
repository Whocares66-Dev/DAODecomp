#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual ~GraphicsStructuresManager();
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
    virtual Object* FindObjectByHandle(unsigned int handle);
};

}

// FUNCTION: 0x005427B0
bool GraphicsStructures::Object::AttachToObjectNodeByHandle(unsigned int handle, const ECBase::ECString* nodeName)
{
    Object* object = GraphicsStructuresManager::Get()->FindObjectByHandle(handle);
    if (object == 0) {
        return false;
    }
    ObjectNode* target = object->FindNodeByName(nodeName);
    if (target == 0) {
        return false;
    }
    return AttachToObjectNode(object, target, nodeName, 0, 0);
}
