#include "ECBase/ECDynArray.h"
#include "Math/VectorUA4f.h"

typedef Math::VectorUA4f Element;
typedef std::vector<Element> VectorStorage;
typedef ECBase::ECDynArray<Element> VectorArray;

// VC8 leaves these operations out of line in the vector assignment.
template <> bool VectorStorage::_Buy(size_type);
template <> template <> Element *VectorStorage::_Ucopy<Element *>(Element *, Element *, Element *);
template <> Element *stdext::unchecked_copy(Element *, Element *, Element *);

// FUNCTION: 0x004F2F90 std::vector<Math::VectorUA4f>::clear
template __declspec(noinline) void VectorStorage::clear();

template __forceinline VectorStorage &VectorStorage::operator=(const VectorStorage &);

// FUNCTION: 0x004F33D0
template <> inline __declspec(noinline) VectorArray &VectorArray::Assign(const VectorArray &other)
{
    VectorStorage::operator=(other);
    return *this;
}

// Emit the specialization here while its callers remain in ECDynArray.cpp.
extern __declspec(selectany)
VectorArray &(VectorArray::*const g_vectorUA4fAssignment)(const VectorArray &) = &VectorArray::Assign;
