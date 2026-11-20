#include <memory>
namespace Multithreading {
template<class T> struct SynchSafePointer {
    T* pointer; int count; int extra;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
struct Object;
struct Ops { void* unused; void (__fastcall *release)(Object*, int); };
struct Object { int pad[2]; Ops* ops; };
struct Ref { Object* p; int pad; ~Ref() { if (p) p->ops->release(p, 0); } };
struct Elem { Ref ref; Multithreading::SynchSafePointer<int> safe; };
// FUNCTION: 0x00528FC0 std::_Destroy_range
template void std::_Destroy_range(Elem*, Elem*, std::allocator<Elem>&, std::_Nonscalar_ptr_iterator_tag);
