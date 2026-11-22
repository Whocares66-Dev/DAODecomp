#define Object DependencyObjectHeaderView
#include "GraphicsStructures/Dependency.h"
#undef Object
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    void DeleteAll(bool deleteElements);
    int unk0;
    T* first;
    T* last;
    int unkC;

    struct Iter {
        const ECDynArray* a;
        T* p;
        Iter(const ECDynArray* arr, T* ptr) : a(arr), p(ptr) {}
        Iter operator--(int) {
            Iter old(a, p);
            --p;
            if (p > a->last || p < a->first) _invalid_parameter_noinfo();
            return old;
        }
        void inc() {
            if (!(p < a->last)) _invalid_parameter_noinfo();
            ++p;
        }
    };
    __forceinline int sizeFrom(T* f) const { return f == 0 ? 0 : (int)(last - f); }
    __forceinline int size() const { return first == 0 ? 0 : (int)(last - first); }
    __forceinline T* begin() const {
        T* f = first;
        T* r = f;
        if (f == 0 || size() == 0) {
            r = 0;
        } else {
            if (f > last) _invalid_parameter_noinfo();
            if (!(f < last)) _invalid_parameter_noinfo();
        }
        return r;
    }
    __forceinline T* end() const {
        T* r;
        if (first == 0 || size() == 0) {
            r = 0;
        } else {
            T* l = last;
            if (first > l) _invalid_parameter_noinfo();
            struct { T* volatile x; T* volatile y; } keep;
            keep.y = l;
            if (l - 1 > last || l - 1 < first) _invalid_parameter_noinfo();
            T* p = l - 1;
            if (!(p < last)) _invalid_parameter_noinfo();
            r = p + 1;
        }
        return r;
    }
};
}

namespace GraphicsStructures {
class Object {
public:
    void ReleaseDependents();
private:
    int pad0[0x264 / 4];
    ECBase::ECDynArray<Dependency*> dependents;
};
}

// FUNCTION: 0x0054DCC0
void GraphicsStructures::Object::ReleaseDependents()
{
    Dependency** it;
    ECBase::ECDynArray<Dependency*>* d = &dependents;
    Dependency** f = d->first;
    if (f == 0 || d->sizeFrom(f) == 0) {
        it = 0;
    } else {
        if (f > d->last) _invalid_parameter_noinfo();
        if (!(f < d->last)) _invalid_parameter_noinfo();
        it = f;
    }
    while (it != d->end()) {
        // These two virtual calls take no stack arguments at this call site.
        typedef void (__thiscall *Callback)(Dependency*);
        Dependency* dependency = *it;
        reinterpret_cast<Callback>((*reinterpret_cast<void***>(dependency))[8])(dependency);
        dependency = *it;
        reinterpret_cast<Callback>((*reinterpret_cast<void***>(dependency))[2])(dependency);
        (*it)->Clear();
        ++it;
    }
    dependents.DeleteAll(false);
}
