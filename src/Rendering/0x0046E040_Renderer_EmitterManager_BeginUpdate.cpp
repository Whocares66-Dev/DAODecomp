#include "Renderer/EmitterManager.h"
#include "Graphics/ISceneInstance.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "Multithreading/ThreadManager.h"
#include "Physics/IPhysicsScene.h"
#include "Physics/PhysicsActor.h"
#include "Stub.h"

namespace GraphicsStructures {
void LockParticleVertexPools();
}

// FUNCTION: 0x0046E040
void Renderer::EmitterManager::BeginUpdate(void* scene, void* unused)
{
    if (s_updateEnabled) {
        contacts.Clear(false);
        Physics::IPhysicsScene* physScene = static_cast<Physics::IPhysicsScene*>(
            static_cast<Graphics::ISceneInstance*>(scene)->GetPhysicsScene(0));
        if (physScene) {
            physScene->GetFilteredContacts(&contacts);
            for (unsigned int i = 0; i < contacts.InlineSize(); ++i) {
                GraphicsStructures::PhysicsSpriteParticle* p = 0;
                if (contacts[i].ownerA && static_cast<Physics::PhysicsActor*>(contacts[i].ownerA)->GetUnk48() == 6) {
                    p = static_cast<GraphicsStructures::PhysicsSpriteParticle*>(reinterpret_cast<Stub*>(contacts[i].ownerA)->GetDword_0x14());
                } else if (contacts[i].ownerB && static_cast<Physics::PhysicsActor*>(contacts[i].ownerB)->GetUnk48() == 6) {
                    p = static_cast<GraphicsStructures::PhysicsSpriteParticle*>(reinterpret_cast<Stub*>(contacts[i].ownerB)->GetDword_0x14());
                } else {
                    continue;
                }
                if (p) {
                    p->OnContact(&contacts[i].pointX, &contacts[i].normalX);
                }
            }
        }
        if (lockSplatBuffers) {
            GraphicsStructures::LockParticleVertexPools();
            unsigned int count = splatEmitters.InlineSize();
            for (unsigned int i = 0; i < count; ++i) {
                splatEmitters[i]->LockSplatBuffer();
            }
        }
        Multithreading::TaskGroup& group = taskGroup;
        group.Begin();
        if ((unsigned int)group.GetStageCount() > 0) {
            group.unk19 = false;
            group.unk18 = false;
            Multithreading::ThreadManager::Get()->QueueTask(&group, 0);
        }
    }
}
