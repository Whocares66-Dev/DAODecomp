#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "VC8StringOperations.h"
#include <vector>

namespace Physics { class ShapePrototype; }
namespace Vector3 { namespace Zero { extern float s_vector[3]; extern unsigned int s_guard; } }

namespace RigidBodyStorage {
// The game also constructs this 28-byte string from narrow text.
class wstring {
    unsigned storage[sizeof(std::wstring) / sizeof(unsigned)];
public:
    wstring(const char*);
    wstring(const wchar_t*);
    ~wstring();
    operator const std::wstring&() const { return *reinterpret_cast<const std::wstring*>(storage); }
};

template<class T> struct vector {
    int unk0; T* first; T* last; T* end;
    static T s_default;
    vector(unsigned int n = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned n);
    __declspec(noalias) void push_back(const T& value);
    __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
    __forceinline T& at(unsigned i) { if (!(i<size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if (i<size()) return at(i); return s_default; }
};
}
namespace ECBase {
template<class T> struct ECDynArray : public RigidBodyStorage::vector<T> {
    static T s_default;
    void DeleteAll(bool);
    __forceinline T& operator[](unsigned i) { if (i < this->size()) return this->at(i); return s_default; }
};
}
namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {};
class LinkedObjectPrototype { public: virtual ~LinkedObjectPrototype(); Graphics::IMemoryFootprint* Footprint() { return reinterpret_cast<Graphics::IMemoryFootprint*>(this + 1); } };
struct ZeroCopy {
    float v[3];
    ZeroCopy() {
        if ((Vector3::Zero::s_guard & 1) == 0) {
            Vector3::Zero::s_guard = Vector3::Zero::s_guard | 1;
            Vector3::Zero::s_vector[0] = 0.0f;
            Vector3::Zero::s_vector[1] = 0.0f;
            Vector3::Zero::s_vector[2] = 0.0f;
        }
        v[0] = Vector3::Zero::s_vector[0];
        v[1] = Vector3::Zero::s_vector[1];
        v[2] = Vector3::Zero::s_vector[2];
    }
};
struct Tail {
    int pad; int i50; bool b54; float f58; float f5C; int i60;
    Tail() { i50 = -1; b54 = true; f58 = 10.0f; i60 = 0; f5C = 0.0f; }
};
}
namespace RigidBodyStorage {
template<> __forceinline Physics::JointPrototype*& vector<Physics::JointPrototype*>::operator[](unsigned i) { if (i < size()) return at(i); return ECBase::ECDynArray<Physics::JointPrototype*>::s_default; }
template<> __forceinline Physics::LinkedObjectPrototype*& vector<Physics::LinkedObjectPrototype*>::operator[](unsigned i) { if (i < size()) return at(i); return ECBase::ECDynArray<Physics::LinkedObjectPrototype*>::s_default; }
}
namespace Physics {
class RigidBodyPrototype : public Graphics::IMemoryFootprint {
public:
    RigidBodyStorage::vector<ShapePrototype*> v4;
    RigidBodyStorage::vector<JointPrototype*> v14;
    RigidBodyStorage::vector<LinkedObjectPrototype*> v24;
    int pad2[3]; ZeroCopy zc; Tail tail; std::wstring name;
    RigidBodyPrototype();
    virtual ~RigidBodyPrototype();
    virtual void GetMemoryFootprint(int*, int*);
    void SetName(const std::wstring&);
    void AddJoint(unsigned int);
    bool SplitByShape(std::vector<RigidBodyPrototype*>&);
    RigidBodyPrototype* ScalarDelete(unsigned char);
};
}
