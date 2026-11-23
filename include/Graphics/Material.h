#pragma once
#include "Graphics/IMemoryFootprint.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {

#if !defined(DAO_DECL_VECTOR) || defined(vector) || defined(std) || defined(ECBase)
#if !defined(vector) && !defined(std) && !defined(ECBase)
#define DAO_DECL_VECTOR
#endif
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
#endif


#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
class wstring { public: int pad[5]; int unk30; int pad34; wstring(); wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); };
#endif

}
namespace Multithreading {

#if !defined(DAO_DECL_SYNCHSAFEPOINTERLISTBASE) || defined(SynchSafePointerListBase) || defined(std) || defined(ECBase)
#if !defined(SynchSafePointerListBase) && !defined(std) && !defined(ECBase)
#define DAO_DECL_SYNCHSAFEPOINTERLISTBASE
#endif
class SynchSafePointerListBase { public: SynchSafePointerListBase(); virtual ~SynchSafePointerListBase() {} virtual bool IsUnreferenced() { return false; } int GetVectorByteSize_0x8(); int strongCount; char pad08[0x30]; };
#endif


#if !defined(DAO_DECL_SYNCHSAFEPOINTERLIST) || defined(SynchSafePointerList) || defined(std) || defined(ECBase)
#if !defined(SynchSafePointerList) && !defined(std) && !defined(ECBase)
#define DAO_DECL_SYNCHSAFEPOINTERLIST
#endif
template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase { public: SynchSafePointerList(); ~SynchSafePointerList(); };
#endif

}
namespace Graphics { class MaterialPass; class MaterialTechnique; }
namespace ECBase {

#if !defined(DAO_DECL_ECDYNARRAY) || defined(ECDynArray) || defined(std) || defined(ECBase)
#if !defined(ECDynArray) && !defined(std) && !defined(ECBase)
#define DAO_DECL_ECDYNARRAY
#endif
template<class T> class ECDynArray : public std::vector<T> { public: T* Back(); void DeleteAll(bool); T* At(unsigned i) { if (this->first != 0) { if (i < (unsigned)this->count()) return &(*this)[i]; } return &s_default; } static T s_default; };
#endif

}
namespace Graphics {

#if !defined(DAO_DECL_MATERIALPASS) || defined(MaterialPass) || defined(std) || defined(ECBase)
#if !defined(MaterialPass) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALPASS
#endif
class MaterialPass { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); };
#endif


#if !defined(DAO_DECL_MATERIALTECHNIQUE) || defined(MaterialTechnique) || defined(std) || defined(ECBase)
#if !defined(MaterialTechnique) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALTECHNIQUE
#endif
class MaterialTechnique { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual ECBase::ECDynArray<MaterialPass*>* vf0C(); };
#endif


#if !defined(DAO_DECL_MATERIALSEMANTIC) || defined(MaterialSemantic) || defined(std) || defined(ECBase)
#if !defined(MaterialSemantic) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALSEMANTIC
#endif
class MaterialSemantic { public: virtual ~MaterialSemantic(); virtual void GetMemoryFootprint(int*,int*); int GetDword_0x3C(); bool Validate(); MaterialTechnique* GetTechnique(); void SelectTechnique(); void NotifyPasses(void*); };
#endif





#if !defined(DAO_DECL_MATERIAL) || defined(Material) || defined(std) || defined(ECBase)
#if !defined(Material) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIAL
#endif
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
#endif

}
#define unk30 unk1C.unk30


