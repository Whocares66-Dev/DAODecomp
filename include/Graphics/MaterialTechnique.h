#pragma once
#include "Graphics/IMemoryFootprint.h"
#include <windows.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
class Stub { public: void NoOp(); };
namespace ECBase {
template<class T> class ECDynArray {
public:
 T* first; T* last; static T s_default;
 unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
 __forceinline T& operator[](unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first+n); }
 T* At(unsigned int index) { if (first != 0) { if (index < size()) return &(*this)[index]; } return &s_default; }
};
}
#include <string>
#include <vector>
namespace Graphics {

struct TechniquePassState {
    int data[3];
    TechniquePassState();
    ~TechniquePassState() { reinterpret_cast<Stub*>(this)->NoOp(); }
};
class TechniquePassArray : public std::vector<void*> {
public:
    explicit TechniquePassArray(unsigned count = 0) : std::vector<void*>(count) {}
    using std::vector<void*>::_Myfirst;
    using std::vector<void*>::_Mylast;
    void** data() { return empty() ? 0 : &front(); }
};
class VertexStreamMask { public: int unk0, unk4, unk8; void Merge(const VertexStreamMask&); };
class MaterialPass : public IMemoryFootprint { public:
 virtual bool Load(); virtual void Apply(); virtual bool Validate(); virtual void Rebind(); virtual void ApplyParameter(); virtual bool vf1C();
 VertexStreamMask* GetVertexStreamMask(); void VisitShaders(void*);
};
class MaterialTechnique : public IMemoryFootprint {
public:
 virtual ~MaterialTechnique(); virtual void GetMemoryFootprint(int*, int*); virtual void vf08(); virtual std::vector<MaterialPass*>* vf0C(); virtual void* GetPass(unsigned int);
 bool ValidatePasses(); bool Validate(); void VisitShaders(void*); MaterialTechnique(); void AddPass(MaterialPass*);
 std::wstring name; bool unk20; unsigned char unk21, unk22, unk23;
 TechniquePassState pr; TechniquePassArray vec;
};
}
