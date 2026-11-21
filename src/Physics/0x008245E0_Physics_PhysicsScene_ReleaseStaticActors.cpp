#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    bool empty() const { return size() == 0; }
    T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    T& At(unsigned int i) {
        if (i < size()) {
            return (*this)[i];
        }
        return s_default;
    }
    T& Back() { return At(size() - 1); }
    int pad0;
    T* first;
    T* last;
    int pad1;
    static T s_default;
};
}

namespace Physics {
class PhysicsScene {
public:
    void ReleaseNxActor(NxActor* nxActor);
    void ReleaseStaticActors();
    char pad0[0xE4];
    ECBase::ECDynArray<NxActor*> loadedActors;   // +0xE4
};
}

// FUNCTION: 0x008245E0
void Physics::PhysicsScene::ReleaseStaticActors()
{
    while (!loadedActors.empty()) {
        ReleaseNxActor(loadedActors.Back());
    }
}
