extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Multithreading {
class SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerListBase() {}
    virtual bool IsUnreferenced() { return false; }
    int GetVectorByteSize_0x8();
    int strongCount;
};

template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    ~SynchSafePointerList();
};
}

namespace Graphics { class MaterialSemantic; }
namespace std {
template<class T> class vector {
public:
 int count() const { return first == 0 ? 0 : last - first; }
 __forceinline T* At(unsigned i) {
  if (first != 0) {
   if (i < (unsigned)count()) return &(*this)[i];
  }
  return &s_default;
 }
 __forceinline T& operator[](unsigned i) { if (!(i < (unsigned)count())) _invalid_parameter_noinfo(); return *(first+i); }
 int alval; T* first; T* last; T* end;
 static T s_default;
};
}
namespace Graphics {
class MaterialSemantic {
public:
    virtual ~MaterialSemantic();
    virtual void GetMemoryFootprint(int* a, int* b);
};

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class Material : public Multithreading::SynchSafePointerList<Material>, public IMemoryFootprint {
public:
    virtual ~Material();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void FindSemanticByName();
    virtual void vf1C();
    virtual void vf20();
    virtual void AddSemantic();
    virtual void vf28();
    virtual bool SetDefaultSemantic(void* semantic);
    virtual void Validate();
    virtual void DeleteSemantics();
    std::vector<MaterialSemantic*> semantics;
    char pad18[0x18];
    int unk30;
};
}
// FUNCTION: 0x00503410
void Graphics::Material::GetMemoryFootprint(int* systemBytes, int* otherBytes) {
    int* piVar2 = systemBytes;
    *piVar2 = 0;
    *otherBytes = 0;
    *piVar2 = *piVar2 + GetVectorByteSize_0x8() + 0x78;
    *piVar2 = *piVar2 + unk30 * 2;
    int count = semantics.count();
    int i = 0;
    if (count > 0) {
        do {
            Graphics::MaterialSemantic** elem = semantics.At(i);
            int a, b;
            (*elem)->GetMemoryFootprint(&a, &b);
            *piVar2 = *piVar2 + a;
            *otherBytes = *otherBytes + b;
            i = i + 1;
        } while (i < count);
    }
}
