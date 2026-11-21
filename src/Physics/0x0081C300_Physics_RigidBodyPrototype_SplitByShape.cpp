extern "C" void __cdecl _invalid_parameter_noinfo();
#include "Graphics/IMemoryFootprint.h"
namespace std {
class wstring { public: int pad[7]; };
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    void resize(unsigned n);
    __declspec(noalias) void push_back(const T& value);
    __forceinline unsigned size() const { if (first == 0) return 0; return last-first; }
    __forceinline T& at(unsigned i) { if (!(i<size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) { if (i < size()) return at(i); return s_default; }
};
}
namespace Physics {
class ShapePrototype : public Graphics::IMemoryFootprint {
public: virtual ShapePrototype* Clone();
};
class JointPrototype;
class LinkedObjectPrototype;
class RigidBodyPrototype : public Graphics::IMemoryFootprint {
public:
    std::vector<ShapePrototype*> v4;
    std::vector<JointPrototype*> v14;
    std::vector<LinkedObjectPrototype*> v24;
    int pad34[7];
    int unk50;
    bool unk54;
    float unk58, unk5C;
    int unk60;
    std::wstring name;
    RigidBodyPrototype();
    virtual ~RigidBodyPrototype();
    virtual void GetMemoryFootprint(int*,int*);
    void SetName(const std::wstring&);
    bool SplitByShape(std::vector<RigidBodyPrototype*>& outVector);
};
}
// FUNCTION: 0x0081C300
bool Physics::RigidBodyPrototype::SplitByShape(std::vector<RigidBodyPrototype*>& outVector) {
    outVector.resize(0);
    if (v14.size()) return false;
    if (v24.size()) return false;
    if (v4.size() < 2) return false;
    for (unsigned i=0; i<v4.size(); ++i) {
        RigidBodyPrototype* obj = new RigidBodyPrototype;
        ShapePrototype* shape = v4[i]->Clone();
        obj->v4.push_back(shape);
        obj->unk50=unk50;
        obj->unk54=unk54;
        obj->unk58=unk58;
        obj->unk5C=unk5C;
        obj->unk60=unk60;
        obj->SetName(name);
        outVector.push_back(obj);
    }
    return true;
}
