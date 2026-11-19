namespace GraphicsStructures {
class Object;

class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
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
    virtual Object* GetObject(int objectId);
};

class Object {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void* FindNodeByName(void* name);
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
    virtual void vf3D();
    virtual void vf3E();
    virtual void vf3F();
    virtual void vf40();
    virtual bool vf104(void* ownNodeName, Object* target, void* targetNode);
    virtual bool AttachEmitterTargetToObjectNode(void* ownNodeName, int targetObjectId, void* targetNodeName);
};
}

// FUNCTION: 0x00542860
bool GraphicsStructures::Object::AttachEmitterTargetToObjectNode(void* ownNodeName, int targetObjectId, void* targetNodeName)
{
    GraphicsStructuresManager* manager = GraphicsStructuresManager::Get();
    Object* target = manager->GetObject(targetObjectId);
    if (target == 0) {
        return false;
    }
    void* targetNode = target->FindNodeByName(targetNodeName);
    if (targetNode == 0) {
        return false;
    }
    return vf104(ownNodeName, target, targetNode);
}
