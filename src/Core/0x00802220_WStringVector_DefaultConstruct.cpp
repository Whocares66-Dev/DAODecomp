#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

class WStringVector {
public:
    void DefaultConstruct();
};

// FUNCTION: 0x00802220
void WStringVector::DefaultConstruct()
{
    ECBase::ECDynArray<ECBase::ECString>* v = reinterpret_cast<ECBase::ECDynArray<ECBase::ECString>*>(this);
    v->ECBase::ECDynArray<ECBase::ECString>::ECDynArray(0);
}
