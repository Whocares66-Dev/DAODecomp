#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Eclipse/IGraphicsInternal.h"

extern Eclipse::IGraphicsInternal *g_graphics;

// From
// src/Rendering/0x005426E0_GraphicsStructures_Object_FindRootNodeByName.cpp
// FUNCTION: 0x005426E0
GraphicsStructures::ObjectNode *GraphicsStructures::Object::FindRootNodeByName(const ECBase::ECString *name)
{
    if (rootNode != 0)
    {
        return rootNode->FindNodeByName(name);
    }
    return 0;
}

// From src/Rendering/0x00546D10_GraphicsStructures_Object_RegisterBoneNode.cpp
// FUNCTION: 0x00546D10
void GraphicsStructures::Object::RegisterBoneNode(int index, ObjectNode *node)
{
    ECBase::ECString *name = reinterpret_cast<ECBase::ECString *>(node->GetName());
    if (headBaseNodeIndex == -1)
    {
        bool eq = name->operator==(*(const ECBase::ECString *)GetHeadBaseNodeName());
        if (eq)
        {
            headBaseNodeIndex = index;
            goto done;
        }
    }
    if (trackedNode == 0 && g_graphics != 0)
    {
        if (g_graphics->IsGameRenderingEnabled())
        {
            if (name->EqualsNoCase(&s_rootBoneName))
            {
                trackedNode = node;
            }
        }
    }
done:
    if (index != -1 && (unsigned)index < boneNodes.size())
        boneNodes[index] = node;
}

#include "GraphicsStructures/Dependency.h"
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

// From src/Rendering/0x00548A70_GraphicsStructures_Object_BindEmittersToFollowedActorShapes.cpp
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

// Candidate for 0x0054D860 GraphicsStructures::Object::AttachToObjectNode.
#include "Math/VectorUA4f.h"

// Out of line in the exe (0x004E9640, one folded body for pointer elements),
// its body visible to its callers.
template <class T> void ECBase::ECDynArray<T>::RemoveValue(const T &value)
{
    this->erase(std::remove(this->begin(), this->end(), value), this->end());
}

// From src/Rendering/0x0054D860_GraphicsStructures_Object_AttachToObjectNode.cpp
// FUNCTION: 0x0054D860
bool GraphicsStructures::Object::AttachToObjectNode(Object *targetObject, ObjectNode *targetNode,
                                                    const ECBase::ECString *nodeName,
                                                    const Math::VectorUA4f *offsetTranslation,
                                                    const Math::VectorUA4f *offsetRotation)
{
    if (targetObject == 0)
        return false;
    if (targetNode == 0)
        return false;
    if (nodeName->empty())
        return false;
    {
        unsigned i = 0;
        bool foundTarget = false;
        ECBase::ECDynArray<Dependency *> *array = &dependencies;
        unsigned int count = array->size();
        Dependency *attach = 0;
        bool reusedAttachment = false;
        do
        {
            if (i >= count)
                break;
            Dependency *__restrict d = *array->GetOrDefault(i);
            Dependency *value = d;
            if (d->IsAttachment() && d->target == targetObject)
            {
                foundTarget = true;
                if (d->targetNode != targetNode)
                {
                    d->OnDetached();
                    d->Detach();
                    array->RemoveValue(value);
                    delete d;
                }
                else
                {
                    attach = d;
                    d->appliedThisFrame = false;
                    reusedAttachment = true;
                }
            }
            ++i;
        } while (!foundTarget);
        if (attach == 0)
        {
            ObjectAttachDependency *created = new ObjectAttachDependency(this);
            attach = created;
            created->Initialize(targetObject, targetNode, nodeName);
            array->push_back(attach);
            created->OnAttached();
        }
        if (offsetTranslation != 0)
        {
            if (((ObjectAttachDependency *volatile &)attach)->IsObjectAttachment())
            {
                ((ObjectAttachDependency *volatile &)attach)->SetOffsetTranslation(offsetTranslation);
            }
        }
        if (offsetRotation != 0)
        {
            if (((ObjectAttachDependency *volatile &)attach)->IsObjectAttachment())
            {
                ((ObjectAttachDependency *volatile &)attach)->SetOffsetRotation(Math::VectorUA4f(*offsetRotation));
            }
        }
        transformsPending = true;
        EnsureTransformsUpdated();
        if (!reusedAttachment)
        {
            for (unsigned int k = 0; k < emitters.size(); ++k)
            {
                emitters[k]->UpdateMotionFrames(true);
            }
        }
        targetObject->BindEmittersToPhysics(this);
        return true;
    }
}
