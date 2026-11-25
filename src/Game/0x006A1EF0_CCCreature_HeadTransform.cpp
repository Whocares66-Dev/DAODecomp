#include "CCCreature.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/IAnimatable.h"
#include "GraphicsStructures/ObjectNode.h"

// The node name is the caller's temporary, built before the lookup's receiver.
static __forceinline GraphicsStructures::ObjectNode* FindNodeNamed(Graphics::IAnimatable* animatable, const ECBase::ECString& name)
{
    return animatable->FindNodeByName(&name);
}

// FUNCTION: 0x006A1EF0
bool CCCreature::HeadTransform(float* out)
{
    AnimBase* anim = GetAnimation();
    if (anim != 0)
    {
        Graphics::IBaseObject* model = anim->modelLods->currentModel;
        if (model != 0)
        {
            if (model->AsAnimatable() != 0)
            {
                GraphicsStructures::ObjectNode* child;
                {
                    child = FindNodeNamed(model->AsAnimatable(), L"head");
                }
                if (child != 0)
                {
                    child->EnsureTransformsUpdated();
                    child->GetWorldTranslation(out);
                    return true;
                }
            }
        }
    }
    return false;
}