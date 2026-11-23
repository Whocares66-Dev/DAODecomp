#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
#include "MaterialObjectRef.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
template<> class vector<unsigned int, allocator<unsigned int> > {
public:
    vector(unsigned int n = 0);
    ~vector();
    void push_back(const unsigned int& v);
private:
    int pad[4];
};
}

class DwordSource {
public:
    virtual void vf0();
    virtual void vf4();
    virtual ECBase::ECString* GetString();
};

class IRenderableNode {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* GetMaterialInstance();
};

namespace PtrVector_AtOrDefault {
extern IRenderableNode* s_default;
}

template<class T> struct PtrVec {
    T** first;
    T** last;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(((int)last - (int)first) >> 2); }
    __forceinline T** at(unsigned int i) {
        if (i < size())
            return &(*this)[i];
        return &PtrVector_AtOrDefault::s_default;
    }
    T*& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
};

namespace GraphicsStructures {
class Object {
public:
    std::vector<unsigned int> FindMaterialInstancesByName(void* name);
private:
    int pad0[0x64 / 4];
    PtrVec<IRenderableNode> nodes;
};
}

// FUNCTION: 0x0054CCA0
std::vector<unsigned int> GraphicsStructures::Object::FindMaterialInstancesByName(void* name)
{
    std::vector<unsigned int> result;
    int count = nodes.size();
    for (int i = 0; i < count; ++i) {
        unsigned int inst = (unsigned int)(*nodes.at(i))->GetMaterialInstance();
        if (inst != 0) {
            // The verified declaration is void, but this caller consumes the ABI return register.
            typedef void* (MaterialObjectRef::*ShaderPointerGetter)();
            void* sp = (((MaterialObjectRef*)inst)->*reinterpret_cast<ShaderPointerGetter>(&MaterialObjectRef::GetShaderPointer))();
            DwordSource* d = (DwordSource*)((Stub*)sp)->GetDword_0x0();
            ECBase::ECString* s = d->GetString();
            if (s->EqualsNoCase((ECBase::ECString*)name) == true) {
                result.push_back(inst);
            }
        }
    }
    return result;
}
