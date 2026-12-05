#include "PCH/ScriptingPCH.h"
#include "ECBase/ECDynArray.h"
#include "CCArea.h"

class CCItem;

// FUNCTION: 0x0066DD20 ECBase::ECDynArray<CreatureTreeEntry>::DataOrNull
template CreatureTreeEntry *ECBase::ECDynArray<CreatureTreeEntry>::DataOrNull();

// FUNCTION: 0x0066DF50 ECBase::ECDynArray<CCItem*>::Back
template CCItem *&ECBase::ECDynArray<CCItem *>::Back();
