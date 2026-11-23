#include "GraphicsStructures/ObjectNodeCrust.h"

namespace GraphicsStructures {

class ObjectBlueprint;

class CrustHookMap {
public:
    unsigned int GetNodeCount(unsigned int hookId);
};

class Object {
public:
    int pad0[0x274 / 4];
    CrustHookMap* crustMap;
    bool isCrustEffect;
    unsigned char flag279;
};

class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual ObjectNode* Instantiate(char** cursor, unsigned int* auxiliary, Object* owner, Object* target, ObjectBlueprint* objectBlueprint, unsigned int readerWord) = 0;
    virtual unsigned int GetNodeSize() = 0;
    virtual unsigned int GetTreeSize(Object* target);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode();
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(void* names);
    virtual unsigned char GetUseVariationTint();
    virtual void CollectResourceFootprint(void* collector);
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
    char pad4[0x130 - 4];
    void InitNode(Object* owner, unsigned int* auxiliary, ObjectNode* node, unsigned int readerWord);
};

class ObjectNodeCrustBlueprint : public ObjectNodeBlueprint {
public:
    int hookId;
    virtual ~ObjectNodeCrustBlueprint();
    virtual void GetMemoryFootprint(int* size, int* extra);
    virtual ObjectNode* Instantiate(char** cursor, unsigned int* auxiliary, Object* owner, Object* target, ObjectBlueprint* objectBlueprint, unsigned int readerWord);
    virtual unsigned int GetNodeSize();
    virtual unsigned int GetTreeSize(Object* target);
    virtual void vf50();
    virtual void vf8C();
    virtual int GetHookID();
    virtual ObjectNodeCrust* InstantiateHook(char** cursor, unsigned int* auxiliary, Object* owner, Object* target, ObjectBlueprint* objectBlueprint, unsigned int readerWord);
};

}

// The matched 0x005B3020 source identifies this as a placement-new factory.


// FUNCTION: 0x005B3080
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeCrustBlueprint::Instantiate(char** cursor, unsigned int* auxiliary, Object* owner, Object* target, ObjectBlueprint* objectBlueprint, unsigned int readerWord)
{
    if (target != 0) {
        unsigned int count = 0;
        ObjectNodeCrust* node = 0;
        CrustHookMap* map = target->crustMap;
        if (map != 0) {
            count = map->GetNodeCount(hookId);
            node = static_cast<ObjectNodeCrust*>(ObjectNodeCrust::Create(*cursor, owner, this));
            *cursor += sizeof(ObjectNodeCrust);
            InitNode(owner, auxiliary, node, readerWord);
            node->unk180 = -1;
        }

        for (unsigned int i = 0; i < count; ++i) {
            node->AddChild(InstantiateHook(cursor, auxiliary, owner, target, objectBlueprint, readerWord));
        }
        if (count > 0) {
            owner->flag279 = 1;
        }
        return node;
    }
    return InstantiateHook(cursor, auxiliary, owner, target, objectBlueprint, readerWord);
}

