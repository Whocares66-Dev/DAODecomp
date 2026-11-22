extern "C" int __cdecl isdigit(int c);
extern "C" void __cdecl _invalid_parameter_noinfo();
#include "Graphics/IMemoryFootprint.h"

namespace ECBase {
class ECString {
public:
    int proxy;
    union { wchar_t buf[8]; wchar_t* ptr; } u;
    unsigned size;
    unsigned cap;
    __forceinline const wchar_t* data() const { if (cap >= 8) return u.ptr; return u.buf; }
    __forceinline wchar_t operator[](unsigned i) const { if (i <= size) return data()[i]; return 0; }
};
}
namespace std {
template<class T> struct vector {
    int proxy; T* first; T* last; T* limit;
    struct iterator {
        vector* c; T* p;
        iterator(T* x, vector* v) : c(v), p(x) {}
        T& operator*() const { if (!(p < c->last)) _invalid_parameter_noinfo(); return *p; }
        iterator& operator++() { if (!(p < c->last)) _invalid_parameter_noinfo(); ++p; return *this; }
        bool operator==(const iterator& o) const { if (c != o.c) _invalid_parameter_noinfo(); return p == o.p; }
        bool operator!=(const iterator& o) const { return !(*this == o); }
    };
    iterator begin() { T* p = first; if (!(p <= last)) _invalid_parameter_noinfo(); return iterator(p, this); }
    iterator end() { T* p = last; if (!(first <= p)) _invalid_parameter_noinfo(); return iterator(p, this); }
};
}
namespace Physics {
class PhysicsScene;
class PhysicsActor {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80();
    virtual ECBase::ECString* GetName();
};
class IPhysicsObject : public Graphics::IMemoryFootprint { public: PhysicsScene* scene; };
class PhysicsObject : public IPhysicsObject {
public:
    virtual void vf08();
    virtual void CreateActor();
    virtual PhysicsActor* FindActorByLooseName(const ECBase::ECString& name);
    std::vector<PhysicsActor*> actors;
};
}
// FUNCTION: 0x008398F0
Physics::PhysicsActor* Physics::PhysicsObject::FindActorByLooseName(const ECBase::ECString& name)
{
    for (std::vector<PhysicsActor*>::iterator it = actors.begin(); it != actors.end(); ++it) {
        const ECBase::ECString& a = *(*it)->GetName();
        unsigned len = name.size;
        if (len == a.size && len != 0) {
            bool matched = true;
            for (unsigned i = 0; i < len; ++i) {
                if (a[i] != name[i]) {
                    if (i + 1 == len || a[i + 1] != L'.' || name[i + 1] != L'.' || !isdigit(a[i]) || !isdigit(name[i])) { matched = false; break; }
                }
            }
            if (matched) return *it;
        }
    }
    return 0;
}
