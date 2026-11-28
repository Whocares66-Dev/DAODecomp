#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"

template <>
GraphicsStructures::Dependency *&ECBase::ECDynArray<GraphicsStructures::Dependency *>::operator[](unsigned int);
template <>
GraphicsStructures::EmitterPhysicsBindRule *ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule>::Begin();
template <>
GraphicsStructures::EmitterPhysicsBindRule *ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule>::End();

namespace Physics
{
class PhysicsActor;
}

#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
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

// FUNCTION: 0x00548A70
bool __stdcall GraphicsStructures::Object::BindEmittersToFollowedActorShapes(Object *object)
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
