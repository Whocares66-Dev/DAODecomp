#include "PCH/AnimationPCH.h"
#include "AnimBaseVFX.h"
#include "AnimModelLods.h"
namespace ECBase
{
class ECString;
}
namespace Graphics
{
class IBaseObject;
}

unsigned char g_vfxModelLoadInProgress;

// From src/Animation/0x00A67830_AnimBaseVFX_AnimBaseVFX.cpp
// FUNCTION: 0x00A67830
AnimBaseVFX::AnimBaseVFX()
{
    flags = 0x10;
}

// From src/Animation/0x00A67850_AnimBaseVFX_AnimBaseVFX.cpp
// FUNCTION: 0x00A67850
AnimBaseVFX::~AnimBaseVFX()
{
}

// FUNCTION: 0x00A67860
bool AnimBaseVFX::LoadModel(ECBase::ECString *modelName, unsigned int modelId, unsigned int modelOwner, int zero,
                            Graphics::IBaseObject *crustTarget, unsigned char useCrust)
{
    bool result = false;
    bool isGraphics = Multithreading::GetCurrentThreadId() == g_graphicsThreadId;
    if (isGraphics)
    {
        g_vfxModelLoadInProgress = 1;
    }
    if (useCrust == 1)
    {
        if (crustTarget != 0)
        {
            result = modelLods->LoadCrustModel(modelName, modelName, modelId, modelOwner, zero, crustTarget);
        }
    }
    else
    {
        result = modelLods->LoadModel(modelName, *modelName, modelId, modelOwner, zero, 0);
    }
    if (isGraphics)
    {
        g_vfxModelLoadInProgress = 0;
    }
    SetWeaponTrailsEnabled(true);
    return result;
}

// FUNCTION: 0x00A67900 AnimBaseVFX::`scalar deleting destructor'
