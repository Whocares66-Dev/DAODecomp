#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x00A2DAE0
template <> inline __declspec(noinline) void *ECBase::ECDynArray<ECBase::ECString *>::At(unsigned int index)
{
    if (index < size())
        return &ElementAt(index);
    return &s_default2;
}
extern __declspec(selectany) void *(ECBase::ECDynArray<ECBase::ECString *>::*const g_emit_ECStringPtr_At)(
    unsigned int) = &ECBase::ECDynArray<ECBase::ECString *>::At;

// The assignment at 0x0072BB00 copies four-byte object IDs.
typedef std::vector<unsigned int> ObjectIdVector;
// FUNCTION: 0x0072BB00 std::vector<unsigned int>::operator=
template __declspec(noinline) ObjectIdVector &ObjectIdVector::operator=(const ObjectIdVector &);

// FUNCTION: 0x0053B060 ECBase::ECDynArray<unsigned int>::ECDynArray
template ECBase::ECDynArray<unsigned int>::ECDynArray(const ECDynArray &);

// Defined in ECDynArray_inst_1.cpp (0x004AC430); kept out of line here so 0x005E6B00 is unambiguous.
template <> ECBase::ECDynArray<ECBase::ECString>::ECDynArray(const ECDynArray &);

// FUNCTION: 0x005E6B00 ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >::ECDynArray
template ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >::ECDynArray(const ECDynArray &);
