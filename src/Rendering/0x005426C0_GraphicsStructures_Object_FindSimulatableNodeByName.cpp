namespace GraphicsStructures {
class ObjectNode;

class Object {
public:
    void* FindSimulatableNodeByName(const void* name);
private:
    int pad0[0x4c / 4];
    ObjectNode* rootNode;
};
}

namespace GraphicsStructures {
class ObjectNode {
public:
    void* FindSimulatableNodeByName(const void* name);
};
}

// FUNCTION: 0x005426C0
void* GraphicsStructures::Object::FindSimulatableNodeByName(const void* name)
{
    if (rootNode != 0) {
        return rootNode->FindSimulatableNodeByName(name);
    }
    return 0;
}
