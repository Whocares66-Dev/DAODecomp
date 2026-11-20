#include <vector>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n = 0);
    void FUN_004D8EF0(unsigned int n, T value);
};
}
// FUNCTION: 0x004D9100
ECBase::ECDynArray<ECBase::ECDynArray<void*> >::ECDynArray(unsigned int n)
{
    if (n > 0) FUN_004D8EF0(n, ECBase::ECDynArray<void*>(0));
}
