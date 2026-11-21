#include <vector>

// The target tests size(), then delegates to std::vector::reserve().
// This is the same source shape as ECBase::ECDynArray::ReserveIfAboveSize
// at 0x0072C7E0 and the adjacent 0x0087EA20 specialization.
// The address-library label std::vector<unsigned short>::reserve is suspect.
template<> void std::vector<unsigned short>::reserve(unsigned int);

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void ReserveIfAboveSize(unsigned int n);
};
}

// FUNCTION: 0x0087E9F0
void ECBase::ECDynArray<unsigned short>::ReserveIfAboveSize(unsigned int n)
{
    if (n > size())
        reserve(n);
}
