#include "ECBase/ECString.h"
#include "CAppearance.h"

// FUNCTION: 0x00747BA0
void CAppearance::SetMorphName(const ECBase::ECString* name)
{
    int pos = name->find(L'.', 0);
    headMorphName = pos <= 0 ? *name : const_cast<ECBase::ECString*>(name)->Left(pos);
}
