#include "PCH/PhysicsPCH.h"
#include "GraphicsStructures/PhysicsNodeFunctor.h"

namespace GraphicsStructures
{
struct NodeBase
{
    virtual void Slot0();
    virtual void Slot1();
    virtual int Slot2();
};
} // namespace GraphicsStructures

namespace GraphicsStructures
{
struct PhysicsNode
{
    int unk0;
    NodeBase base;
};
} // namespace GraphicsStructures

// From
// src/Physics/0x00542610_GraphicsStructures_PhysicsNodeFunctor_operator.cpp
namespace GraphicsStructures
{
// FUNCTION: 0x00542610
bool PhysicsNodeFunctor::operator()(void *node)
{
    PhysicsNode *n = (PhysicsNode *)node;
    return n->base.Slot2() != 0;
}

} // namespace GraphicsStructures

void PhysicsNodeFunctor_EmitVtable()
{
    GraphicsStructures::PhysicsNodeFunctor functor;
}
