// Candidate for 0x00542810 GraphicsStructures::Object::DetachFromObjectNodeByHandle.

namespace GraphicsStructures {

class ObjectRef {
public:
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void* FindNodeByName(const void* name) = 0; // slot 4
};

class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
    virtual void vf3C() = 0;
    virtual void vf40() = 0;
    virtual void vf44() = 0;
    virtual void vf48() = 0;
    virtual void vf4C() = 0;
    virtual ObjectRef* FindObjectByHandle(unsigned int handle) = 0; // slot 20 (0x50)
};

class Object {
public:
    virtual ~Object();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf2A();
    virtual void vf2B();
    virtual void vf2C();
    virtual void vf2D();
    virtual void vf2E();
    virtual void vf2F();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf3A();
    virtual void vf3B();
    virtual void vf3C();
    virtual bool DetachFromObjectNodeByHandle(unsigned int handle, const void* nodeName); // slot 61
    virtual bool DetachFromNode(void* node); // slot 62
};

}

// FUNCTION: 0x00542810
bool GraphicsStructures::Object::DetachFromObjectNodeByHandle(unsigned int handle, const void* nodeName)
{
    GraphicsStructuresManager* mgr = GraphicsStructuresManager::Get();
    ObjectRef* ref = mgr->FindObjectByHandle(handle);
    if (ref == 0)
        return false;
    void* node = ref->FindNodeByName(nodeName);
    if (node == 0)
        return false;
    return DetachFromNode(node);
}
