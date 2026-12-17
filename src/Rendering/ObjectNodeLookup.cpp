#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsCloth.h"
#include "GraphicsStructures/Dependency.h"

// BindEmittersToFollowedActorShapes calls this element access out of line (0x00548AC1 -> 0x0053F290, its only
// caller). The body is also At's, but the copy sits in AgeMapKey's object, which uses operator[] and never At.
extern template GraphicsStructures::Dependency *&ECBase::ECDynArray<GraphicsStructures::Dependency *>::operator[](
    unsigned int);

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
        Dependency *firstDependency = object->dependencies[0];
        const ECBase::ECDynArray<Dependency *> &followed = firstDependency->target->dependencies;
        unsigned int count = followed.InlineSize();
        unsigned int i = 0;
        bool done = false;
        for (; !done && i < count; ++i)
        {
            Dependency *dep = followed[i];
            if (dep->IsObjectAttachment() && dep->targetNode != 0)
            {
                ObjectNode *parent = dep->targetNode->parent;
                Physics::PhysicsActor *actor = 0;
                if (parent != 0)
                {
                    actor = parent->GetPhysicsActor();
                }
                unsigned int ecount = object->emitters.InlineSize();
                for (unsigned int j = 0; j < ecount; ++j)
                {
                    ObjectNodeEmitter *em = object->emitters[j];
                    ECBase::ECDynArray<EmitterPhysicsBindRule> &rules = em->emitterBlueprint->physicsBindRules;
                    for (EmitterPhysicsBindRule *r = rules.Begin(); r != rules.End(); ++r)
                    {
                        if (r->type == 4)
                        {
                            result |= em->BindToPhysicsShapes(actor, r->spawnOnSurface, r->useNormalForVelocity);
                        }
                    }
                }
                done = true;
            }
        }
    }
    return result;
}

// FUNCTION: 0x0054DD80
int GraphicsStructures::Object::BindEmittersToPhysics(Graphics::IBaseObject *effect)
{
    Object *object = static_cast<Object *>(effect);
    if (object->emitters.IsEmpty())
        return 2;
    if (physicsObject == 0)
        return object->hasEmitterBindRules ? 1 : 2;
    if (physicsObject->GetBuildState() == 1)
        return 0;
    if (const bool needsBinding = object->hasEmitterBindRules)
    {
        if (attachedObjects.VectorContains(object))
            return 2;

        ECBase::ECString shapeName;
        bool bound = BindCrustEmittersToPhysics(object);
        HasPhysicsNodes();
        for (ObjectNodeEmitter **it = object->emitters.DataOrNull(); it != object->emitters.End(); ++it)
        {
            ObjectNodeEmitter *emitter = *it;
            ObjectNodeEmitterBlueprint *blueprint = static_cast<ObjectNodeEmitterBlueprint *>(emitter->blueprint);
            if (!blueprint->options.physicsObjectSpawnEmitter || emitter->attachmentBound)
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
                for (ObjectNode **node = physicsNodes.DataOrNull(); node != physicsNodes.End(); ++node)
                {
                    if (all)
                    {
                        Physics::PhysicsActor *actor = (*node)->physicsActor;
                        bound |= emitter->BindToPhysicsShapes(actor, rule->spawnOnSurface, rule->useNormalForVelocity);
                    }
                    else if (byNode && *(*node)->GetName() == rule->name)
                    {
                        Physics::PhysicsActor *actor = (*node)->physicsActor;
                        bound |= emitter->BindToPhysicsShapes(actor, rule->spawnOnSurface, rule->useNormalForVelocity);
                    }
                    else
                    {
                        Physics::PhysicsActor *actor = (*node)->physicsActor;
                        if (actor == 0)
                            continue;
                        for (Physics::ShapeRef *shape = actor->shapes.DataOrNull(); shape != actor->shapes.End();
                             ++shape)
                        {
                            shape->GetShapeName(&shapeName);
                            if (byShape && shapeName == rule->name)
                                bound |= emitter->BindToPhysicsShapes(actor, rule->spawnOnSurface,
                                                                      rule->useNormalForVelocity);
                        }
                    }
                }
            }
        }
        if (bound)
            attachedObjects.push_back(object);
    }
    return 2;
}
