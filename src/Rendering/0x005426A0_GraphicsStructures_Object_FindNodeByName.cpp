namespace GraphicsStructures {
class ObjectNode {
public:
    void* FindNodeByName(const wchar_t* name);
};

class Object {
public:
    void* FindNodeByName(const wchar_t* name);
private:
    int pad0[0x58 / 4];
    ObjectNode* rootNode;
};
}

// FUNCTION: 0x005426A0
void* GraphicsStructures::Object::FindNodeByName(const wchar_t* name)
{
    if (rootNode != 0)
        return rootNode->FindNodeByName(name);
    return 0;
}
