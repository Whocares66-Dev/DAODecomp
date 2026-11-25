// Candidate for 0x00A67830 AnimBaseVFX::AnimBaseVFX. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "AnimBase.h"


class AnimBaseVFX : public AnimBase {
public:
    AnimBaseVFX();
    virtual ~AnimBaseVFX();  // override: slot 0 (+0x0)
};

// FUNCTION: 0x00A67830
AnimBaseVFX::AnimBaseVFX()
{
    flags = 0x10;
}
