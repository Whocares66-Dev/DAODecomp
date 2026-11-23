#pragma once
// The technique header's private array view and folded-call helper differ
// from the owning block's helpers below. Keep those declarations separate.
#pragma push_macro("ECDynArray")
#pragma push_macro("Stub")
#pragma push_macro("ValidatePasses")
#pragma push_macro("wstring")
#undef ECDynArray
#undef Stub
#undef ValidatePasses
#ifdef DAO_DECL_WSTRING
// MaterialLogicTemp already declared its compact std::wstring.
#undef wstring
#define wstring MaterialTechniqueString
#endif
#define ECDynArray MaterialTechniqueArrayView
#define Stub MaterialTechniqueStub
#include "Graphics/MaterialTechnique.h"
#pragma pop_macro("wstring")
#pragma pop_macro("ValidatePasses")
#pragma pop_macro("Stub")
#pragma pop_macro("ECDynArray")
#include "Graphics/IMemoryFootprint.h"

#include <xutility>

namespace ECBase {
template<class T> class ECDynArray {
public:
    int proxy;
    unsigned* first;
    unsigned* last;
    unsigned* end;
    ECDynArray(int count);
    ~ECDynArray();
    void push_back(const unsigned& value);
    static T s_default;
    __forceinline T& ForDelete(unsigned i) { if (i < Size()) return Checked(i); return s_default; }
    unsigned size() const { return Size(); }
    unsigned Size() const { if (!first) return 0; return last - first; }
    __forceinline int Count() { int n; if (!first) (volatile int&)n = 0; else (volatile int&)n = Size(); return n; }
    __forceinline T& Checked(unsigned i) { if (!(i < Size())) _invalid_parameter_noinfo(); return (T&)first[i]; }
    __forceinline T& operator[](unsigned i) { if (first && i < Size()) return Checked(i); return s_default; }
};
}
class Stub { public: unsigned char GetByte_0x20(); };
namespace Graphics {

class MaterialLogicBlock : public IMemoryFootprint {
public:
    virtual ~MaterialLogicBlock();
    virtual void GetMemoryFootprint(int*, int*);
    void SetTechnique(void*);
    unsigned char TestsPass(void*);
    bool Validate();
    MaterialTechnique* SelectTechnique(void*);
    void VisitShaders(void*);
    MaterialLogicBlock();
    void AddChild(unsigned int);
    ECBase::ECDynArray<MaterialLogicBlock*> children;
    MaterialTechnique* technique14;
    bool flag18;
    int unk1C;
};
}



