#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
// Candidate for 0x0079B2C0 CCTriggerAreaTransition::CCTriggerAreaTransition.
// SmartObject's vtable uses the base definitions of these two methods.
// Keep their signatures and absorb the pure specifiers as in SmartObject's constructors.
#include <intrin.h>
#include "Gff4/TypeWord.h"
#include "EffectMatcherVector.h"
#include "EffectList.h"
#include "CCTriggerAreaTransition.h"
// The CCObject implementation identifies the effect visual slot by this name.
// Observable.h supplies a smaller declaration of its observer pointer target.



// FUNCTION: 0x0079B2C0
CCTriggerAreaTransition::CCTriggerAreaTransition()
{
    this->loadScreenId = 0;
}
