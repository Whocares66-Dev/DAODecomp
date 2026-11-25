#include "AnimModelLods.h"
#include "AnimBase.h"
class AnimModelInstance; 
// FUNCTION: 0x00A61900
bool AnimBase::SetOpacity(float a, bool b)
{ AnimModelInstance* m = (AnimModelInstance *)(((AnimModelLods* volatile&)modelLods)->currentModel); return ApplyModelOpacity(m,a,b); }
