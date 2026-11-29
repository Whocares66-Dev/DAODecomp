#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

template <> ECBase::ECString *ECBase::ECDynArray<ECBase::ECString *>::s_default2 = 0; // 0x00C4BE48

// FUNCTION: 0x00A2DAE0
template <> void *ECBase::ECDynArray<ECBase::ECString *>::At(unsigned int index)
{
    if (index < size())
        return &ElementAt(index);
    return &s_default2;
}

// The assignment at 0x0072BB00 copies four-byte object IDs.
typedef std::vector<unsigned int> ObjectIdVector;
// FUNCTION: 0x0072BB00 std::vector<unsigned int>::operator=
template __declspec(noinline) ObjectIdVector &ObjectIdVector::operator=(const ObjectIdVector &);

// FUNCTION: 0x0053B060
template <> ECBase::ECDynArray<unsigned int>::ECDynArray(const ECDynArray &other)
{
    ObjectIdVector::operator=(other);
}
