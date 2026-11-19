namespace GraphicsStructures {
class ObjectNode {
public:
    void* FindNodeByName(const void* name);
};

class Object {
public:
    void* FindRootNodeByName(const void* name);
private:
    int pad0[0x58 / 4];
    ObjectNode* rootNode;
};
}

// FUNCTION: 0x005426E0
void* GraphicsStructures::Object::FindRootNodeByName(const void* name)
{
    if (rootNode != 0) {
        return rootNode->FindNodeByName(name);
    }
    return 0;
}
