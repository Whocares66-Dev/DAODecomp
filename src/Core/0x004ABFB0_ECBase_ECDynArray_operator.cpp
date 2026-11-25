// ECDynArray<ECBase::ECString>::operator==: the vectors' comparison (std::operator== 0x004ABEF0, out of line).
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

template<class T> bool ECBase::ECDynArray<T>::operator==(const ECDynArray& other)
{
    return static_cast<const std::vector<T>&>(*this) == static_cast<const std::vector<T>&>(other);
}

// FUNCTION: 0x004ABFB0 ECBase::ECDynArray<ECBase::ECString>::operator==
template bool ECBase::ECDynArray<ECBase::ECString>::operator==(const ECBase::ECDynArray<ECBase::ECString>&);
