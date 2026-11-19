// Candidate for 0x00543660 GraphicsStructures::Object::AttachEmitterTargetToObjectNode.

void* operator new(unsigned int size);
void operator delete(void* p);

namespace GraphicsStructures {
class ObjectNodeEmitterTarget;

class Dependency {
public:
    Dependency();
    virtual ~Dependency();
    void Initialize(void* target, void* node, const void* nodeName);
private:
    int pad0[(0x2C - 4) / 4];
};

class NodeAttachDependency : public Dependency {
public:
    __forceinline NodeAttachDependency(ObjectNodeEmitterTarget* t) : Dependency(), target(t) {}
    ObjectNodeEmitterTarget* target;
};

class ObjectNodeEmitterTarget {
public:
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
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void DeleteAttachDependency();   // slot 27 (+0x6C)
    void SetFollowObject(Dependency* target);
};

class ObjectNode {
public:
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
    virtual const void* GetNodeName();   // slot 10 (+0x28)
    virtual void vf2C();
    virtual void vf30();
    virtual int GetType();               // slot 13 (+0x34)
private:
    int pad0[(0x418 - 4) / 4];
public:
    ObjectNodeEmitterTarget* emitterTarget;
};

class Object {
public:
    bool AttachEmitterTargetToObjectNode(const void* emitterNodeName, void* targetObject, void* targetNode);
private:
    void* FindRootNodeByName(const void* name);
};
}

// FUNCTION: 0x00543660
bool GraphicsStructures::Object::AttachEmitterTargetToObjectNode(const void* emitterNodeName, void* targetObject, void* targetNode)
{
    bool result = false;
    ObjectNode* node = (ObjectNode*)((Object*)((char*)this - 8))->FindRootNodeByName(emitterNodeName);
    if (node != 0) {
        if (node->GetType() == 6 || node->GetType() == 0x13) {
            ObjectNodeEmitterTarget* target = node->emitterTarget;
            if (target != 0) {
                target->DeleteAttachDependency();
                if (targetObject != 0) {
                    Dependency* dep = new NodeAttachDependency(target);
                    const void* name = ((ObjectNode*)targetNode)->GetNodeName();
                    dep->Initialize(targetObject, targetNode, name);
                    target->SetFollowObject(dep);
                }
                result = true;
            }
        }
    }
    return result;
}
