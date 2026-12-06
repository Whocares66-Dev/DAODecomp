#include "PCH/GraphicsPCH.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsCloth.h"
#include "GraphicsStructures/Dependency.h"

template __declspec(noinline) GraphicsStructures::ObjectNodeEmitter **ECBase::ECDynArray<
    GraphicsStructures::ObjectNodeEmitter *>::Begin();
template __declspec(noinline) GraphicsStructures::ObjectNodeEmitter **ECBase::ECDynArray<
    GraphicsStructures::ObjectNodeEmitter *>::End();
template __declspec(noinline) GraphicsStructures::ObjectNode **ECBase::ECDynArray<
    GraphicsStructures::ObjectNode *>::Begin();
template __declspec(noinline) GraphicsStructures::ObjectNode **ECBase::ECDynArray<
    GraphicsStructures::ObjectNode *>::End();
template __declspec(noinline) Physics::ShapeRef *ECBase::ECDynArray<Physics::ShapeRef>::Begin();
template __declspec(noinline) Physics::ShapeRef *ECBase::ECDynArray<Physics::ShapeRef>::End();
template __declspec(noinline) bool std::vector<GraphicsStructures::ObjectNodeEmitter *>::empty() const;
template __declspec(noinline) GraphicsStructures::Dependency *&ECBase::ECDynArray<
    GraphicsStructures::Dependency *>::operator[](unsigned int);
template __declspec(noinline) GraphicsStructures::EmitterPhysicsBindRule *ECBase::ECDynArray<
    GraphicsStructures::EmitterPhysicsBindRule>::Begin();
template __declspec(noinline) GraphicsStructures::EmitterPhysicsBindRule *ECBase::ECDynArray<
    GraphicsStructures::EmitterPhysicsBindRule>::End();

static __forceinline GraphicsStructures::Dependency *&GetDependency(
    ECBase::ECDynArray<GraphicsStructures::Dependency *> &deps, unsigned int index)
{
    if (index < deps.size())
    {
        if (!(index < deps.size()))
            _invalid_parameter_noinfo();
        GraphicsStructures::Dependency **p = deps.RawFirst();
        _ReadWriteBarrier();
        p += index;
        return *p;
    }
    return deps.s_default;
}

// From src/Rendering/0x00548A70_GraphicsStructures_Object_BindEmittersToFollowedActorShapes.cpp
// FUNCTION: 0x00548A70
bool GraphicsStructures::Object::BindEmittersToFollowedActorShapes(Object *object)
{
    bool result = false;
    if (object != 0 && object->GetCrustMap() == 0)
    {
        if (object->dependencies.InlineSize() == 0)
        {
            return false;
        }
        ECBase::ECDynArray<Dependency *> *followed = &object->dependencies[0]->target->dependencies;
        unsigned int count = followed->InlineSize();
        unsigned int i = 0;
        bool done = false;
        do
        {
            if (i >= count)
            {
                break;
            }
            Dependency *dep = GetDependency(*followed, i);
            if (dep->IsObjectAttachment() && dep->targetNode != 0)
            {
                ObjectNode *parent = dep->targetNode->parent;
                Physics::PhysicsActor *actor = 0;
                if (parent != 0)
                {
                    actor = reinterpret_cast<Physics::PhysicsActor *>(
                        static_cast<Physics::ISimulatableNode *>(parent)->GetPhysicsActor());
                }
                unsigned int ecount = object->emitters.InlineSize();
                unsigned int j = 0;
                if (ecount > 0)
                {
                    do
                    {
                        ObjectNodeEmitter *em = object->emitters[j];
                        ECBase::ECDynArray<EmitterPhysicsBindRule> *rules = &em->emitterBlueprint->physicsBindRules;
                        EmitterPhysicsBindRule *r = rules->Begin();
                        EmitterPhysicsBindRule *rend = rules->End();
                        if (r != rend)
                        {
                            do
                            {
                                if (r->type == 4)
                                {
                                    result = result |
                                             em->BindToPhysicsShapes(actor, r->spawnOnSurface, r->useNormalForVelocity);
                                }
                                ++r;
                                rend = rules->End();
                            } while (r != rend);
                        }
                        ++j;
                    } while (j < ecount);
                }
                done = true;
            }
            ++i;
        } while (!done);
    }
    return result;
}

// FUNCTION: 0x0054DD80
int GraphicsStructures::Object::BindEmittersToPhysics(Graphics::IBaseObject *effect)
{
    Object *object = static_cast<Object *>(effect);
    if (object->emitters.empty())
        return 2;
    if (physicsObject == 0)
        return object->hasEmitterBindRules ? 1 : 2;
    if (physicsObject->GetColumnCount() == 1)
        return 0;
    bool needsBinding = object->hasEmitterBindRules;
    _ReadWriteBarrier();
    if (!needsBinding)
        return 2;
    if (attachedObjects.VectorContains(object))
        return 2;

    ECBase::ECString shapeName;
    bool bound = BindCrustEmittersToPhysics(object);
    HasPhysicsNodes();
    for (ObjectNodeEmitter **it = object->emitters.Begin(); it != object->emitters.End(); ++it)
    {
        ObjectNodeEmitter *emitter = *it;
        ObjectNodeEmitterBlueprint *blueprint = static_cast<ObjectNodeEmitterBlueprint *>(emitter->blueprint);
        if (!(blueprint->flags130 & 2) || emitter->b4c0)
            continue;
        ECBase::ECDynArray<EmitterPhysicsBindRule> &rules = blueprint->physicsBindRules;
        for (EmitterPhysicsBindRule *rule = rules.Begin(); rule != rules.End(); ++rule)
        {
            bool all = rule->type == 1;
            bool byNode = rule->type == 2;
            bool byShape = rule->type == 3;
            bool followed = rule->type == 4;
            if (followed)
            {
                bound |= BindEmittersToFollowedActorShapes(object);
                continue;
            }
            for (ObjectNode **node = physicsNodes.Begin(); node != physicsNodes.End(); ++node)
            {
                if (all)
                {
                    Physics::PhysicsActor *actor = (*node)->physicsActor;
                    bound |= emitter->BindToPhysicsShapes(actor, rule->spawnOnSurface, rule->useNormalForVelocity);
                }
                else if (byNode && *static_cast<ECBase::ECString *>((*node)->GetName()) == rule->name)
                {
                    Physics::PhysicsActor *actor = (*node)->physicsActor;
                    bound |= emitter->BindToPhysicsShapes(actor, rule->spawnOnSurface, rule->useNormalForVelocity);
                }
                else
                {
                    Physics::PhysicsActor *actor = (*node)->physicsActor;
                    if (actor == 0)
                        continue;
                    for (Physics::ShapeRef *shape = actor->shapes.Begin(); shape != actor->shapes.End(); ++shape)
                    {
                        shape->GetShapeName(&shapeName);
                        if (byShape && shapeName == rule->name)
                            bound |=
                                emitter->BindToPhysicsShapes(actor, rule->spawnOnSurface, rule->useNormalForVelocity);
                    }
                }
            }
        }
    }
    if (bound)
        attachedObjects.push_back(object);
    return 2;
}
