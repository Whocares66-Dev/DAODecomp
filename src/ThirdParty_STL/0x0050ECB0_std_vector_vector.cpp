#include <vector>
#include <string>

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n = 0);
};
}

// The unwind entry destroys a fully constructed std::vector base, matching
// the ECDynArray count-constructor pattern proven at 0x004D9100.
// FUNCTION: 0x0050ECB0
ECBase::ECDynArray<std::wstring>::ECDynArray(unsigned int n)
{
    if (n > 0) resize(n, std::wstring());
}
