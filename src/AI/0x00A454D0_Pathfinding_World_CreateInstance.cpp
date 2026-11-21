#include <new>
namespace Pathfinding {
class World {
public:
    World();
    ~World();
    static World* s_instance;
    static World* CreateInstance();
    int pad0[0xe4/4];
};
}
template<class T> struct AllocationGuard {
    T* ptr;
    __forceinline AllocationGuard(T* p) : ptr(p) {}
    __forceinline ~AllocationGuard() throw() { if (ptr) ::operator delete(ptr); }
    __forceinline void release() { ptr = 0; }
};
// FUNCTION: 0x00A454D0
Pathfinding::World* Pathfinding::World::CreateInstance()
{
    World* p = s_instance;
    if (!p) {
        p = (World*)::operator new(sizeof(World));
        AllocationGuard<World> guard(p);
        if (p) p->World::World();
        else p = 0;
        guard.release();
        s_instance = p;
    }
    return s_instance;
}

