// Each header describes a different partial view of the owning object.
#define Object ObjectNodeOwner
#define IMemoryFootprint ObjectNodeIMemoryFootprint
#define ISimulatableNode ObjectNodeISimulatableNode
#define IAnimatableNode ObjectNodeIAnimatableNode
#include "GraphicsStructures/ObjectNode.h"
#undef IAnimatableNode
#undef ISimulatableNode
#undef IMemoryFootprint
#undef Object

#define Object DependencyOwner
#define wstring DependencyWideString
#include "GraphicsStructures/Dependency.h"
#undef wstring
#undef Object
namespace GraphicsStructures {

class Object {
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
    virtual void SetRoom(void* room);
public:
    int pad0[0x4c / 4];
    ObjectNode* rootNode;
    int pad1[(0x250 - 0x54) / 4];
    void* room;
    int pad2[2];
    Core::VectorBase dependents;
};

}

// FUNCTION: 0x00548D50
void GraphicsStructures::Object::SetRoom(void* newRoom)
{
    void* r = newRoom;
    if (r != room) {
        GraphicsStructures::ObjectNode* node = rootNode;
        room = r;
        if (node != 0) {
            node->SetRoom(r);
        }
        GraphicsStructures::Dependency** volatile begin;
        GraphicsStructures::Dependency** volatile end;
        dependents.GetVectorRange((void**)&begin, (void**)&end);
        GraphicsStructures::Dependency** p = begin;
        GraphicsStructures::Dependency** last = end;
        for (; p != last; ++p) {
            GraphicsStructures::Dependency* d = (GraphicsStructures::Dependency*)*p;
            typedef char (__fastcall *DependencyPredicate)(Dependency*, void*);
            DependencyPredicate* methods = *reinterpret_cast<DependencyPredicate**>(d);
            if (methods[6](d, methods) == 1) {
                GraphicsStructures::Object* o = reinterpret_cast<Object*>((*p)->owner);
                ((GraphicsStructures::Object*)((char*)o + 8))->SetRoom(r);
            }
        }
    }
}