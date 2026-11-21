#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <vector>

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
}
// FUNCTION: 0x0081EE40
ECBase::ECDynArray<NxShape*>::ECDynArray(unsigned int count)
{
    NxShape* initial[1] = {};
    if (count > 0) resize(count, initial[0]);
}
