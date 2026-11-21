#include <vector>

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(T* first, unsigned int count);
};
}

// The caller builds the run/walk animation-ID arrays from static int arrays.
// This pointer/count operation initializes a vector base, then assigns its range.
// FUNCTION: 0x00A6CA90
template<> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int* first, unsigned int count)
{
    if (first != 0)
        assign(first, first + count);
}
