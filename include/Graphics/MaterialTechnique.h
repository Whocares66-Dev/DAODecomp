#pragma once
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
namespace std {
struct wstring { int pad[5]; int unk18; int pad1C; wstring(); ~wstring(); };
struct pair_tree_bool { int pad[3]; pair_tree_bool(); ~pair_tree_bool() { ((Stub*)this)->NoOp(); } };
template<class T> struct vector {
 int alval; T* first; T* last; T* end;
 __forceinline unsigned size() const {
     if (!first)
         return 0;
     return static_cast<unsigned>(last - first);
 }
 __forceinline T* data() {
     T* p = first;
     if (!p || static_cast<unsigned>(last - p) <= 0)
         return 0;
     if (p > last)
         _invalid_parameter_noinfo();
     if (p >= last)
         _invalid_parameter_noinfo();
     return p;
 }
 vector(unsigned n = 0); void _Tidy() throw(); ~vector() { _Tidy(); }
 __declspec(noinline) void push_back(const T& v) { if (last != end) *last++ = v; }
};
}
namespace Graphics {
class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint(unsigned*, unsigned*) = 0; };
class VertexStreamMask { public: int unk0, unk4, unk8; void Merge(const VertexStreamMask&); };
class MaterialPass : public IMemoryFootprint { public:
 virtual bool Load(); virtual void Apply(); virtual bool Validate(); virtual void Rebind(); virtual void ApplyParameter(); virtual bool vf1C();
 VertexStreamMask* GetVertexStreamMask(); void VisitShaders(void*);
};
class MaterialTechnique : public IMemoryFootprint {
public:
 virtual ~MaterialTechnique(); virtual void GetMemoryFootprint(unsigned*, unsigned*); virtual void vf08(); virtual std::vector<MaterialPass*>* vf0C(); virtual void* GetPass(unsigned int);
 bool ValidatePasses(); bool Validate(); void VisitShaders(void*); MaterialTechnique(); void AddPass(MaterialPass*);
 std::wstring name; bool unk20; unsigned char unk21, unk22, unk23;
 std::pair_tree_bool pr; std::vector<void*> vec;
};
}
