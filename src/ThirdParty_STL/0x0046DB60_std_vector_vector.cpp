#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <vector>

namespace Physics {
struct Contact {
    NxShape* unk00;
    NxShape* unk04;
    NxVec3 unk08;
    NxVec3 unk14;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    explicit ECDynArray(unsigned int n);
};
}

// FUNCTION: 0x0046DB60
template<>
ECBase::ECDynArray<Physics::Contact>::ECDynArray(unsigned int n)
{
    if (n > 0)
        resize(n);
}
