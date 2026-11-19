namespace GraphicsStructures {
class ObjectNode;

class Object {
public:
    void SetClothSimulationEnabled(bool enabled);
    void SetClothSimulationInTree(bool enabled, ObjectNode* node);
private:
    int pad0[0x50 / 4];
    ObjectNode* rootNode;
};
}

// FUNCTION: 0x00543E10
void GraphicsStructures::Object::SetClothSimulationEnabled(bool enabled)
{
    Object* full = reinterpret_cast<Object*>(reinterpret_cast<char*>(this) - 8);
    full->SetClothSimulationInTree(enabled, rootNode);
}
