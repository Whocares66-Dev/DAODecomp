#include <vector>

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(T* first, unsigned int count);
};
}

// The caller uses ECDynArray<unsigned int>::s_default when indexing this object.
// Constructs an empty array and assigns the supplied range if nonnull.
// FUNCTION: 0x00A3CCF0
ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int* first, unsigned int count)
{
    if (first != 0)
        assign(first, first + count);
}
