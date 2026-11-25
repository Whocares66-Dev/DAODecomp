// Candidate for 0x00A61770 AnimBase::Create.

#include "AnimBaseWield.h"
#include "AnimBaseHead.h"
#include "AnimBaseParts.h"
#include "AnimBase.h"





class AnimBaseVFX : public AnimBase {
public:
    AnimBaseVFX();
};

// FUNCTION: 0x00A61770
AnimBase* AnimBase::Create(int type)
{
    AnimBase* result = 0;
    switch (type) {
    case 1:
        result = new AnimBase();
        break;
    case 2:
        result = new AnimBaseWield();
        break;
    case 4:
        result = new AnimBaseHead();
        break;
    case 8:
        result = new AnimBaseParts();
        break;
    case 0x10:
        result = new AnimBaseVFX();
        break;
    }
    return result;
}
