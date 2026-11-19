namespace GraphicsStructures {

class ObjectNode {
public:
    virtual ~ObjectNode();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void* FindNodeByName(const void* nodeName);
};

class GraphicsStructuresManager {
public:
    static void* Get();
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
    virtual ObjectNode* FindNodeByHandle(unsigned int handle);
};

class Object {
public:
    virtual ~Object();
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
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual bool AttachToObjectNodeByHandle(unsigned int handle, const void* nodeName);
    virtual bool AttachToObjectNode(void* ownNode, void* targetNode, const void* nodeName, int a, int b);
};

}

// FUNCTION: 0x005427B0
bool GraphicsStructures::Object::AttachToObjectNodeByHandle(unsigned int handle, const void* nodeName)
{
    GraphicsStructures::GraphicsStructuresManager* mgr = (GraphicsStructures::GraphicsStructuresManager*)GraphicsStructures::GraphicsStructuresManager::Get();
    GraphicsStructures::ObjectNode* node = mgr->FindNodeByHandle(handle);
    if (node == 0) {
        return false;
    }
    void* target = node->FindNodeByName(nodeName);
    if (target == 0) {
        return false;
    }
    return AttachToObjectNode(node, target, nodeName, 0, 0);
}
