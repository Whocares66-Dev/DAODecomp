#include <intrin.h>
namespace GraphicsStructures {

class VSlots {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C(void* visitor);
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
    virtual void vf38(void* visitor);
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
    virtual void vf70(void* visitor);
};

class ObjectNodeBlueprintData {
public:
    char pad0[0x120];
    void* drawBatch;  // +0x120
};

class ObjectNodeBlueprint {
public:
    ObjectNodeBlueprintData ObjectNodeBlueprint_data;
};

class Visitor {
public:
    int pad0[9];
    unsigned flags;  // +0x24
};

class ObjectNode;

}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    unsigned Size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned i) {
        T* p = first;
        if (i < Size()) {
            _ReadWriteBarrier();
            return p[i];
        }
        return s_default;
    }
};
}

namespace GraphicsStructures {

class ObjectNode {
public:
    void CollectResourceFootprint(void* visitor);
    char pad0[0x10];
    ECBase::ECDynArray<ObjectNode*> children;  // +0x10
    char pad1[0x150 - 0x1c];
    void* materialInstance;  // +0x150
    char pad2[0x16c - 0x154];
    void* drawBatch;  // +0x16c
    char pad3[0x174 - 0x170];
    ObjectNodeBlueprint* blueprint;  // +0x174
    char pad4[0x179 - 0x178];
    unsigned char baked;  // +0x179
};

}

// FUNCTION: 0x0055E4E0
void GraphicsStructures::ObjectNode::CollectResourceFootprint(void* visitor)
{
    Visitor* v = (Visitor*)visitor;
    unsigned saved = v->flags;
    if (baked != 0) {
        v->flags = saved | 1;
    }
    if (drawBatch != 0) {
        ((VSlots*)drawBatch)->vf38(visitor);
    }
    if (blueprint != 0 && blueprint->ObjectNodeBlueprint_data.drawBatch != 0) {
        ((VSlots*)blueprint->ObjectNodeBlueprint_data.drawBatch)->vf38(visitor);
    }
    if (materialInstance != 0) {
        ((VSlots*)materialInstance)->vf0C(visitor);
    }
    v->flags = saved;
    for (unsigned i = 0; i < children.Size(); ++i) {
        ((VSlots*)children[i])->vf70(visitor);
    }
}
