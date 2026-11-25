#include "CCCreature.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "CAppearance.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "GraphicsStructures/ObjectNode.h"

extern float g_defaultCreatureHeight;

// The node name is the caller's temporary, built before the lookup's receiver.
static __forceinline GraphicsStructures::ObjectNode* FindNodeNamed(Graphics::IAnimatable* animatable, const ECBase::ECString& name)
{
    return animatable->FindNodeByName(&name);
}

// FUNCTION: 0x006A1A30
float CCCreature::GetHeight(bool a)
{
    CAppearance* app = appearance;
    if (app != 0 && !a)
    {
        return app->height;
    }
    AnimBase* anim = GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject* n = anim->modelLods->currentModel;
        if (n != 0 && n->AsAnimatable() != 0)
        {
            GraphicsStructures::ObjectNode* e;
            {
                e = FindNodeNamed(n->AsAnimatable(), L"head");
            }
            if (e != 0)
            {
                Math::Vector4f vec;
                vec.x = 0.0f;
                vec.y = 0.0f;
                vec.z = 0.0f;
                vec.w = 1.0f;
                e->EnsureTransformsUpdated();
                e->GetWorldTranslation(&vec.x);
                double z = vec.z;
                return (float)(z - n->GetPlace().z);
            }
        }
    }
    return g_defaultCreatureHeight;
}