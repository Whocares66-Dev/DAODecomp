#pragma once
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
 int alval; T* first; T* last; T* end;
 vector(int dummy = 0);
 void _Tidy() throw();
 ~vector() { _Tidy(); }
 int count() const { return first == 0 ? 0 : last-first; }
 unsigned int size() const;
 int size() { return first == 0 ? 0 : last-first; }
 T* At(unsigned i) { if (first != 0) { if (i < (unsigned)count()) return &(*this)[i]; } return &s_default; }
 __forceinline T& operator[](unsigned i) { if (!(i < (unsigned)count())) _invalid_parameter_noinfo(); return first[i]; }
 void push_back(const T& v);
 static T s_default;
};
class wstring { public: int pad[5]; int unk30; int pad34; wstring(); ~wstring(); };
}
namespace Multithreading {
class SynchSafePointerListBase { public: SynchSafePointerListBase(); virtual ~SynchSafePointerListBase() {} virtual bool IsUnreferenced() { return false; } int GetVectorByteSize_0x8(); int strongCount; char pad08[0x30]; };
template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase { public: SynchSafePointerList(); ~SynchSafePointerList(); };
}
namespace Graphics { class MaterialPass; class MaterialTechnique; }
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> { public: T* At(unsigned i) { if (this->first != 0) { if (i < (unsigned)this->count()) return &(*this)[i]; } return &s_default; } static T s_default; };
}
namespace Graphics {
class MaterialPass { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); };
class MaterialTechnique { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual ECBase::ECDynArray<MaterialPass*>* vf0C(); };
class MaterialSemantic { public: virtual ~MaterialSemantic(); virtual void GetMemoryFootprint(int*,int*); int GetDword_0x3C(); bool Validate(); MaterialTechnique* GetTechnique(); void SelectTechnique(); void NotifyPasses(void*); };
class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint(int*,int*) = 0; };
class Material : public Multithreading::SynchSafePointerList<Material>, public IMemoryFootprint {
public:
 Material(); virtual ~Material();
 virtual void GetMemoryFootprint(int*,int*);
 virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14();
 virtual void* FindSemanticByName(void*); virtual void vf1C(); virtual void VisitPassShaders(void*); virtual void AddSemantic(MaterialSemantic*); virtual void vf28(); virtual bool SetDefaultSemantic(void*); virtual bool Validate(); virtual void DeleteSemantics();
 void* FindSemanticById(int); void RebindPasses(); void SelectTechniques();
 static std::wstring s_defaultSemanticName; static int s_nextSerial;
 std::vector<MaterialSemantic*> semantics;
 void* unk18; std::wstring unk1C; bool unk38; int serial;
};
}
#define unk30 unk1C.unk30


