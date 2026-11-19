namespace GraphicsStructures {

class NodeName {
public:
    int pad0;
    int data;
    int pad1[4];
    unsigned int capacity;
};

class AnimationTree {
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
    virtual bool PlayNodeOnTree(const void* name, float a, float b);
};

class Object {
public:
    static bool __stdcall PlayNodeOnTree(void* tree, const void* nodeName, float a, float b);
};

}

// FUNCTION: 0x00546DE0
bool __stdcall GraphicsStructures::Object::PlayNodeOnTree(void* tree, const void* nodeName, float a, float b)
{
    const GraphicsStructures::NodeName* n = (const GraphicsStructures::NodeName*)nodeName;
    const void* name;
    if (n->capacity >= 8)
        name = (const void*)n->data;
    else
        name = &n->data;
    return ((GraphicsStructures::AnimationTree*)tree)->PlayNodeOnTree(name, a, b);
}
