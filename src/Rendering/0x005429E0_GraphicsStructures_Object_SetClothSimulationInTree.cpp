namespace GraphicsStructures {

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
    virtual void vf28();
    virtual void vf2C();
    virtual int vf30();
    virtual int GetNodeType();
    unsigned int GetChildCount();
    void* GetChild(unsigned int index);
};

class ObjectNodeCloth {
public:
    void EnableSimulation();
    void DisableSimulation();
};

class Object {
public:
    void SetClothSimulationInTree(bool enable, void* node);
};

}

// FUNCTION: 0x005429E0
void GraphicsStructures::Object::SetClothSimulationInTree(bool enable, void* node)
{
    ObjectNode* n = (ObjectNode*)node;
    if (n->GetNodeType() == 10) {
        if (enable) {
            ((ObjectNodeCloth*)node)->EnableSimulation();
        } else {
            ((ObjectNodeCloth*)node)->DisableSimulation();
        }
    }
    unsigned int count = ((ObjectNode*)node)->GetChildCount();
    unsigned int index = 0;
    if (count > 0) {
        do {
            void* child = ((ObjectNode*)node)->GetChild(index);
            SetClothSimulationInTree(enable, child);
            ++index;
        } while (index < count);
    }
}
