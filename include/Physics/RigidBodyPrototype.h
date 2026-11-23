#pragma once
#include "Graphics/IMemoryFootprint.h"
#pragma push_macro("ShapePrototype")
#undef ShapePrototype
#pragma push_macro("wstring")
#undef wstring
#ifdef DAO_INCLUDE_MESH_SHAPE_PROTOTYPE
#include "Physics/MeshShapePrototype.h"
#elif defined(vector)
// Container-remapped users only store pointers to shapes.
namespace Physics { class ShapePrototype; }
#else
#include "Physics/ShapePrototype.h"
#endif
#include <xutility>
namespace Vector3 { namespace Zero { extern float s_vector[3]; extern unsigned int s_guard; } }


namespace std {
#if defined(DAO_INCLUDE_MESH_SHAPE_PROTOTYPE) || defined(vector)
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wchar_t*);
    wstring(const char*);
    ~wstring();
    wstring& operator=(const wstring&);
};
#else
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::~basic_string();
template<> basic_string<wchar_t>& basic_string<wchar_t>::operator=(const basic_string<wchar_t>&);
#endif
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
template<class T> struct ECDynArray : public std::vector<T> {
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
namespace std {
template<> __forceinline Physics::JointPrototype*& vector<Physics::JointPrototype*>::operator[](unsigned i) { if (i < size()) return at(i); return ECBase::ECDynArray<Physics::JointPrototype*>::s_default; }
template<> __forceinline Physics::LinkedObjectPrototype*& vector<Physics::LinkedObjectPrototype*>::operator[](unsigned i) { if (i < size()) return at(i); return ECBase::ECDynArray<Physics::LinkedObjectPrototype*>::s_default; }
}
namespace Physics {
class RigidBodyPrototype : public Graphics::IMemoryFootprint {
public:
    std::vector<ShapePrototype*> v4;
    std::vector<JointPrototype*> v14;
    std::vector<LinkedObjectPrototype*> v24;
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
#pragma pop_macro("wstring")
#pragma pop_macro("ShapePrototype")
