#include "ECBase/ECString.h"
class CAppearance {
public:
    char pad0[0x1C8];
    ECBase::ECString headMorphName;
    void SetMorphName(const ECBase::ECString* name);
};
// FUNCTION: 0x00747BA0
void CAppearance::SetMorphName(const ECBase::ECString* name)
{
    int pos = name->find(L'.', 0);
    headMorphName = pos <= 0 ? *name : const_cast<ECBase::ECString*>(name)->Left(pos);
}
