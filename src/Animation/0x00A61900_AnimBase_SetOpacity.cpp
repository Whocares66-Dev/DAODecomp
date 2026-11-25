#include "AnimModelLods.h"
#include "AnimBase.h"
class AnimModelInstance; 
// FUNCTION: 0x00A61900
void AnimBase::SetOpacity(float a, bool b)
{ AnimModelInstance* m = (AnimModelInstance *)(((AnimModelLods* volatile&)modelLods)->currentModel); ApplyModelOpacity(m,a,b); }
