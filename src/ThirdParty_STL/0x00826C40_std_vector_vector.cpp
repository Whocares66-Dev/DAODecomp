#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <vector>

namespace ECBase {
// The game's count constructor wraps a default vector and resizes it.
// The packet's merged declarations and matched 0x004DECD0 establish ECDynArray.
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n);
};
}
// FUNCTION: 0x00826C40
template<>
ECBase::ECDynArray<NxSweepQueryHit>::ECDynArray(unsigned int n)
{
    if (n > 0)
        resize(n);
}

