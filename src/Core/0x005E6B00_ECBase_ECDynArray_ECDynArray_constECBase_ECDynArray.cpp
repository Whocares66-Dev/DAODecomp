#include "ECBase/ECString.h"
#include <vector>

#include "ECBase/ECDynArray.h"




// FUNCTION: 0x005E6B00
template <>
ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >::ECDynArray(const ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >& source)
{
    typedef std::vector<std::vector<std::wstring> > Array;
    ((Array*)this)->operator=(*(const Array*)&source);
}
