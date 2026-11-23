#pragma once
extern "C" void __cdecl _invalid_parameter_noinfo();
extern void* DAT_00c31250;
namespace std {

#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
struct wstring { int pad[7]; wstring(); wstring(const wchar_t*); ~wstring(); };
#endif


#if !defined(DAO_DECL_VECTOR) || defined(vector) || defined(std) || defined(ECBase)
#if !defined(vector) && !defined(std) && !defined(ECBase)
#define DAO_DECL_VECTOR
#endif
template<class T> struct vector {
 int unk00; T* first; T* last; T* end;
 vector(unsigned int n = 0);
 unsigned int size() const { return first == 0 ? 0 : last - first; }
 T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
 void _Tidy() throw(); ~vector() { _Tidy(); }
};
#endif

}
namespace ECBase {

#if !defined(DAO_DECL_ECDYNARRAY) || defined(ECDynArray) || defined(std) || defined(ECBase)
#if !defined(ECDynArray) && !defined(std) && !defined(ECBase)
#define DAO_DECL_ECDYNARRAY
#endif
template<class T> class ECDynArray : public std::vector<T> {
public:
 T& At(unsigned int idx) { if (idx < this->size()) return (*this)[idx]; return *(T*)&DAT_00c31250; }
};
#endif

}
namespace Graphics {

#if !defined(DAO_DECL_MATERIALTECHNIQUE) || defined(MaterialTechnique) || defined(std) || defined(ECBase)
#if !defined(MaterialTechnique) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALTECHNIQUE
#endif
class MaterialTechnique { public: bool Validate(); };
#endif

class MaterialLogicBlock;

#if !defined(DAO_DECL_MATERIALBUILDERTEMP) || defined(MaterialBuilderTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialBuilderTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALBUILDERTEMP
#endif
class MaterialBuilderTemp {
public:
 MaterialBuilderTemp(unsigned int kind);
 virtual ~MaterialBuilderTemp() {}
 virtual void Build() = 0;
 virtual void ReadAttributes(const wchar_t**) = 0;
 virtual unsigned GetKind();
 int unk04;
};
#endif


#if !defined(DAO_DECL_MATERIALLOGICTEMP) || defined(MaterialLogicTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialLogicTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALLOGICTEMP
#endif
class MaterialLogicTemp : public MaterialBuilderTemp {
public:
 MaterialLogicTemp();
 virtual ~MaterialLogicTemp();
 virtual void Build();
 virtual void ReadAttributes(const wchar_t** attributes);
 virtual void vf10();
 virtual void* vf14();
 virtual void SetName(const std::wstring&);
 virtual void SetTechnique(void* child);
 virtual void AddPass(unsigned int child);
 virtual void AddTestFlags(unsigned int flags);
 __forceinline unsigned size() const { return const_cast<ECBase::ECDynArray<MaterialLogicTemp*>&>(data).size(); }
 std::wstring name;
 ECBase::ECDynArray<MaterialLogicTemp*> data;
 unsigned int unk34;
 MaterialLogicBlock* unk38;
 union { MaterialLogicTemp* technique; unsigned int unk3C; };
};
#endif

}
