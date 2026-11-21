#pragma once
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class MaterialSemanticTemp; }
namespace ECBase { template<class T> struct ECDynArray { static T s_default; }; }
namespace std {
struct wstring { int pad[7]; wstring(); wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); };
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
}
namespace Multithreading { template<class T> class SynchSafePointer { public: T* object; unsigned weak; SynchSafePointer(void*); void Release(); ~SynchSafePointer() { Release(); } T* Get(); }; }
class ResourceHandle { public: ResourceHandle& operator=(const Multithreading::SynchSafePointer<int>&); };
namespace Graphics {
class MaterialSemantic;
class MaterialSemanticTemp { public: virtual ~MaterialSemanticTemp(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual MaterialSemantic* vf18(); };
class Material { public: virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void AddSemantic(MaterialSemantic*); virtual void vf28(const std::wstring&); };
class MaterialBuilderTemp { public: MaterialBuilderTemp(unsigned); virtual ~MaterialBuilderTemp() {} virtual void Build() = 0; virtual void ReadAttributes(const wchar_t**) = 0; virtual void vf0C(); int unk4; };
class MaterialTemp : public MaterialBuilderTemp { public:
 MaterialTemp(Multithreading::SynchSafePointer<int>);
 virtual ~MaterialTemp(); virtual void Build(); virtual void ReadAttributes(const wchar_t**); virtual void SetName(const std::wstring&); virtual void AddSemantic(unsigned); virtual void* GetMaterial(void*);
 std::vector<unsigned int> semantics; std::wstring name; Multithreading::SynchSafePointer<Material> handle;
};
}



