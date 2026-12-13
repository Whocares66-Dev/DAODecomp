#pragma once
// Drafted by tools/gen_headers.py for AnimBaseVFX: verify and fix; every line
// is from what matched files prove. sizeof 0x230 (structs.csv / matched files),
// 0 virtual slots own, 1 overrides.
#include "AnimBase.h"
#include <stddef.h>
namespace ECBase
{
class ECString;
}
namespace Graphics
{
class IBaseObject;
}

class AnimBaseVFX : public AnimBase
{
  public:
    virtual ~AnimBaseVFX(); // override slot 0, 0x00A67900
    AnimBaseVFX();          // 0x00A67830
    bool LoadModel(ECBase::ECString *modelName, unsigned int modelId, unsigned int modelOwner, int zero,
                   Graphics::IBaseObject *crustTarget,
                   unsigned char useCrust); // 0x00A67860
};
