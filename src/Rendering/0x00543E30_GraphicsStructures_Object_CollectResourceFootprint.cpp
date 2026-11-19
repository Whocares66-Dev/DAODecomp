namespace GraphicsStructures {
class ObjectNode {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void CollectResourceFootprint(void* visitor);
};

class Morph {
public:
    void VisitResources(void* visitor);
};

namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
    T* target;
    int unk4;
    T* GetDword_0x0();
};
}

class Object {
public:
    virtual ~Object();
    void CollectResourceFootprint(void* visitor);
private:
    int pad0[0x4C / 4];
    ObjectNode* rootNode;
    int pad1[(0x274 - 0x54) / 4];
    Multithreading::SynchSafePointer<Morph> morphRef;
};
}

// FUNCTION: 0x00543E30
void GraphicsStructures::Object::CollectResourceFootprint(void* visitor)
{
    if (rootNode) {
        rootNode->CollectResourceFootprint(visitor);
    }
    if (morphRef.target) {
        morphRef.GetDword_0x0()->VisitResources(visitor);
    }
}
