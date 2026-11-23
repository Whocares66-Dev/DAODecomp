#pragma once
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class MaterialSemanticTemp; }
namespace ECBase { 
#if !defined(DAO_DECL_ECDYNARRAY) || defined(ECDynArray) || defined(std) || defined(ECBase)
#if !defined(ECDynArray) && !defined(std) && !defined(ECBase)
#define DAO_DECL_ECDYNARRAY
#endif
template<class T> struct ECDynArray { static T s_default; };
#endif
 }
namespace std {

#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
struct wstring { int pad[7]; wstring(); wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); };
#endif


#if !defined(DAO_DECL_VECTOR) || defined(vector) || defined(std) || defined(ECBase)
#if !defined(vector) && !defined(std) && !defined(ECBase)
#define DAO_DECL_VECTOR
#endif
template<class T> struct vector {
 int unk0; T* first; T* last; T* end;
 vector(unsigned int); ~vector() { _Tidy(); } void _Tidy() throw();
 unsigned size() const { return first == 0 ? 0 : last-first; }
 T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 void push_back(const unsigned int&);

 unsigned Count() const { return size(); }
 Graphics::MaterialSemanticTemp** SlotAt(unsigned i) { if (i < size()) return (Graphics::MaterialSemanticTemp**)&(*this)[i]; return &ECBase::ECDynArray<Graphics::MaterialSemanticTemp*>::s_default; }
 Graphics::MaterialSemanticTemp*& At(unsigned i) { if (i < size()) return *(Graphics::MaterialSemanticTemp**)&(*this)[i]; return ECBase::ECDynArray<Graphics::MaterialSemanticTemp*>::s_default; }
};
#endif

}
namespace Multithreading { 
#if !defined(DAO_DECL_SYNCHSAFEPOINTER) || defined(SynchSafePointer) || defined(std) || defined(ECBase)
#if !defined(SynchSafePointer) && !defined(std) && !defined(ECBase)
#define DAO_DECL_SYNCHSAFEPOINTER
#endif
template<class T> class SynchSafePointer { public: T* object; unsigned weak; SynchSafePointer(void*); SynchSafePointer(const SynchSafePointer&); void Release(); ~SynchSafePointer() { Release(); } T* Get(); };
#endif
 }

#if !defined(DAO_DECL_RESOURCEHANDLE) || defined(ResourceHandle) || defined(std) || defined(ECBase)
#if !defined(ResourceHandle) && !defined(std) && !defined(ECBase)
#define DAO_DECL_RESOURCEHANDLE
#endif
class ResourceHandle { public: ResourceHandle& operator=(const Multithreading::SynchSafePointer<int>&); };
#endif

namespace Graphics {
class MaterialSemantic;

#if !defined(DAO_DECL_MATERIALSEMANTICTEMP) || defined(MaterialSemanticTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialSemanticTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALSEMANTICTEMP
#endif
class MaterialSemanticTemp { public: virtual ~MaterialSemanticTemp(); virtual void vf04(); virtual void vf08(); virtual unsigned GetKind(); virtual void vf10(); virtual void vf14(); virtual MaterialSemantic* vf18(); };
#endif


#if !defined(DAO_DECL_MATERIAL) || defined(Material) || defined(std) || defined(ECBase)
#if !defined(Material) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIAL
#endif
class Material { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual unsigned GetKind(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void AddSemantic(MaterialSemantic*); virtual void vf28(const std::wstring&); };
#endif


#if !defined(DAO_DECL_MATERIALBUILDERTEMP) || defined(MaterialBuilderTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialBuilderTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALBUILDERTEMP
#endif
class MaterialBuilderTemp { public: MaterialBuilderTemp(unsigned); virtual ~MaterialBuilderTemp() {} virtual void Build() = 0; virtual void ReadAttributes(const wchar_t**) = 0; virtual unsigned GetKind(); int unk4; };
#endif


#if !defined(DAO_DECL_MATERIALTEMP) || defined(MaterialTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALTEMP
#endif
class MaterialTemp : public MaterialBuilderTemp { public:
 MaterialTemp(Multithreading::SynchSafePointer<Material>);
 virtual ~MaterialTemp(); virtual void Build(); virtual void ReadAttributes(const wchar_t**); virtual void SetName(const std::wstring&); virtual void AddSemantic(unsigned); virtual void* GetMaterial(void*);
 std::vector<unsigned int> semantics; std::wstring name; Multithreading::SynchSafePointer<Material> handle;
};
#endif

}



