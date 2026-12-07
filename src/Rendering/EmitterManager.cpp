// The original translation unit of the object 0x0046D450..0x0046E290 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Multithreading/TaskGroup.h"
#include "GraphicsStructures/EmitterUpdateTask.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "Core/Vector.h"
#include "Renderer/EmitterManager.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "Physics/Contact.h"
#include "Graphics/ISceneSubManager.h"
#include <vector>
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "Multithreading/ThreadManager.h"
#include "Physics/IPhysicsScene.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsParticleActor.h"

namespace GraphicsStructures
{
void UnlockParticleVertexPools();

struct ObjectNodeEmitter;

void LockParticleVertexPools();

} // namespace GraphicsStructures

// FUNCTION: 0x0046D270 std::_Copy_opt<Physics::Contact *,Physics::Contact *,std::forward_iterator_tag>
// FUNCTION: 0x0046D2D0 std::_Copy_backward_opt<Physics::Contact *,Physics::Contact *,std::forward_iterator_tag>
// FUNCTION: 0x0046D340 std::_Fill<Physics::Contact *,Physics::Contact>
// FUNCTION: 0x0046D390 stdext::unchecked_copy<Physics::Contact *,Physics::Contact *>
// FUNCTION: 0x0046D3E0 std::_Uninit_copy<Physics::Contact const *,Physics::Contact *,std::allocator<Physics::Contact> >

// FUNCTION: 0x0046D450
void Renderer::EmitterManager::WaitForUpdate()
{
    if (s_updateEnabled != 0)
    {
        taskGroup.Wait();
        if (lockSplatBuffers)
        {
            GraphicsStructures::UnlockParticleVertexPools();
            unsigned count = splatEmitters.size();
            for (unsigned i = 0; i < count; ++i)
            {
                splatEmitters[i]->UnlockSplatBuffer();
            }
        }
    }
}

// FUNCTION: 0x0046D680
Renderer::EmitterManager::~EmitterManager()
{
}

// FUNCTION: 0x0046DBD0 ECBase::ECDynArray<Physics::Contact>::Clear
template void ECBase::ECDynArray<Physics::Contact>::Clear(bool);

// FUNCTION: 0x0046DCB0 Core::Vector::VectorRemoveValueUnordered<GraphicsStructures::ObjectNodeEmitter *>

// FUNCTION: 0x0046DD80
Renderer::EmitterManager::EmitterManager(void *owner)
    : Graphics::ISceneSubManager(2, owner), contacts(0), splatEmitters(0)
{
    lockSplatBuffers = true;
}

// FUNCTION: 0x0046DE10
void Renderer::EmitterManager::AddObject(void *object)
{
    GraphicsStructures::Object *owner =
        object ? static_cast<GraphicsStructures::Object *>(static_cast<Graphics::IBaseObject *>(object)) : 0;
    for (GraphicsStructures::ObjectNodeEmitter **it = owner->emitters.Begin(); it != owner->emitters.End(); ++it)
    {
        (*it)->manager = this;
        if ((*it)->emitterBlueprint->splat.spawnOnContact)
            splatEmitters.push_back(*it);
        Multithreading::Task *task = (*it)->updateTask;
        taskGroup.tasks.push_back(task);
    }
}

// FUNCTION: 0x0046DF50
void Renderer::EmitterManager::RemoveObject(void *object)
{
    GraphicsStructures::Object *owner =
        object ? static_cast<GraphicsStructures::Object *>(static_cast<Graphics::IBaseObject *>(object)) : 0;
    for (GraphicsStructures::ObjectNodeEmitter **it = owner->emitters.Begin(); it != owner->emitters.End(); ++it)
    {
        (*it)->manager = 0;
        if ((*it)->emitterBlueprint->splat.spawnOnContact)
            reinterpret_cast<Core::Vector *>(&splatEmitters)->VectorRemoveValueUnordered(*it);
        Multithreading::Task *task = (*it)->updateTask;
        reinterpret_cast<Core::Vector *>(&taskGroup.tasks)->VectorRemoveValueUnordered(task);
    }
}

// FUNCTION: 0x0046E040
void Renderer::EmitterManager::BeginUpdate(void *scene, void *unused)
{
    if (s_updateEnabled)
    {
        contacts.Clear(false);
        Physics::IPhysicsScene *physScene =
            static_cast<Physics::IPhysicsScene *>(static_cast<Graphics::ISceneInstance *>(scene)->GetPhysicsScene(0));
        if (physScene)
        {
            physScene->GetFilteredContacts(&contacts);
            for (unsigned int i = 0; i < contacts.InlineSize(); ++i)
            {
                GraphicsStructures::PhysicsSpriteParticle *p = 0;
                if (contacts[i].ownerA && static_cast<Physics::PhysicsActor *>(contacts[i].ownerA)->GetUnk48() == 6)
                {
                    p = static_cast<GraphicsStructures::PhysicsSpriteParticle *>(
                        static_cast<Physics::PhysicsParticleActor *>(contacts[i].ownerA)->GetOwner());
                }
                else if (contacts[i].ownerB &&
                         static_cast<Physics::PhysicsActor *>(contacts[i].ownerB)->GetUnk48() == 6)
                {
                    p = static_cast<GraphicsStructures::PhysicsSpriteParticle *>(
                        static_cast<Physics::PhysicsParticleActor *>(contacts[i].ownerB)->GetOwner());
                }
                else
                {
                    continue;
                }
                if (p)
                {
                    p->OnContact(&contacts[i].point.x, &contacts[i].normal.x);
                }
            }
        }
        if (lockSplatBuffers)
        {
            GraphicsStructures::LockParticleVertexPools();
            unsigned int count = splatEmitters.InlineSize();
            for (unsigned int i = 0; i < count; ++i)
            {
                splatEmitters[i]->LockSplatBuffer();
            }
        }
        Multithreading::TaskGroup &group = taskGroup;
        group.Begin();
        if ((unsigned int)group.GetStageCount() > 0)
        {
            group.removedFromQueue = false;
            group.queueRemovalAcknowledged = false;
            Multithreading::ThreadManager::Get()->QueueTask(&group, 0);
        }
    }
}

int Renderer::EmitterManager::s_updateEnabled = 1;

// the exe folds this body with Graphics::ISceneSubManager::OnObjectEvent (0x00810D30)
void Renderer::EmitterManager::OnObjectEvent(void *object, int kind)
{
    switch (kind)
    {
    case 1:
        RemoveObject(object);
        break;
    case 2:
        AddObject(object);
        break;
    }
}
