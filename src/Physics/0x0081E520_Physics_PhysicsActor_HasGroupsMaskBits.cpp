#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace ECBase {
template <class T> class ECDynArray {
public:
    T* m_first; T* m_last; T* m_end;
    static T s_default;
    __forceinline unsigned int size() const { return m_first == 0 ? 0 : (unsigned int)(m_last - m_first); }
    __forceinline T& at(unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(m_first + i);
    }
    __forceinline T& operator[](unsigned int i) {
        if (i < size()) return at(i);
        return s_default;
    }
};
}
namespace Physics {
class PhysicsActor {
public:
    bool HasGroupsMaskBits(unsigned int mask);
    int pad0[4];
    ECBase::ECDynArray<NxActor*> actors;
};
}
// FUNCTION: 0x0081E520
bool Physics::PhysicsActor::HasGroupsMaskBits(unsigned int mask)
{
    for (unsigned int i = 0; i < actors.size(); ++i) {
        NxU32 n = actors[i]->getNbShapes();
        NxShape* const* shapes = actors[i]->getShapes();
        for (NxU32 j = 0; j < n; ++j) {
            if (shapes[j]->getGroupsMask().bits0 & mask)
                return true;
        }
    }
    return false;
}
