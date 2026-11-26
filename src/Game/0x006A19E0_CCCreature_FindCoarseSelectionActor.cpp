#define NOMINMAX
#include "CCCreature.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Physics/ISimulatable.h"
#include "GraphicsStructures/Object.h"
#include "Physics/PhysicsObject.h"

// FUNCTION: 0x006A19E0
Physics::PhysicsActor* CCCreature::FindCoarseSelectionActor()
{
    static const wchar_t s_coarseSelectionActorName[] = L"CoarseSelectionActor";
    AnimBase* anim = GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject* model = anim->modelLods->currentModel;
        if (model != 0)
        {
            Physics::ISimulatable* simulatable = model->AsSimulatable();
            if (simulatable != 0)
            {
                GraphicsStructures::Object* object = static_cast<GraphicsStructures::Object*>(simulatable->GetAnimatable());
                if (object != 0)
                {
                    Physics::PhysicsObject* physicsObject = object->physicsObject;
                    if (physicsObject != 0)
                    {
                        return static_cast<Physics::PhysicsActor*>(physicsObject->FindActorByName(*reinterpret_cast<const ECBase::ECString*>(s_coarseSelectionActorName)));
                    }
                }
            }
        }
    }
    return 0;
}
