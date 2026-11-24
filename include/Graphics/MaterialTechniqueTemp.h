#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include <windows.h>
#include <xutility>
namespace std {

#if (!defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)) && !(defined(_XSTRING_) && !defined(std))
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
struct wstring { int pad[7]; wstring(); wstring(const wchar_t*); ~wstring(); };
#endif


#if (!defined(DAO_DECL_VECTOR) || defined(vector) || defined(std) || defined(ECBase)) && !(defined(_VECTOR_) && !defined(std))
#if !defined(vector) && !defined(std) && !defined(ECBase)
#define DAO_DECL_VECTOR
#endif
template<class T> struct vector {
    int proxy; T* first; T* last; T* end;
    vector(unsigned int n);
    ~vector() { _Tidy(); }
    void _Tidy() throw();
    void push_back(const T& v);
};
#endif

}
#pragma push_macro("MaterialBuilderTemp")
#undef MaterialBuilderTemp
#pragma push_macro("std")
#pragma push_macro("ECBase")
#pragma push_macro("DAO_DECL_WSTRING")
#if defined(std) || defined(ECBase)
// The base only needs a string reference. Keep it in the original namespace
// when the includer gives the technique's helper types private namespaces.
#undef std
#undef ECBase
#ifndef _XSTRING_
namespace std { class wstring; }
#endif
#ifndef DAO_DECL_WSTRING
#define DAO_DECL_WSTRING
#endif
#endif
#ifndef DAO_DECL_MATERIALBUILDERTEMP
#include "Graphics/MaterialBuilderTemp.h"
#endif
#pragma pop_macro("DAO_DECL_WSTRING")
#pragma pop_macro("ECBase")
#pragma pop_macro("std")

namespace ECBase {

#if (!defined(DAO_DECL_ECDYNARRAY) || defined(ECDynArray) || defined(std) || defined(ECBase)) && !(defined(_VECTOR_) && !defined(std))
#if !defined(ECDynArray) && !defined(std) && !defined(ECBase)
#define DAO_DECL_ECDYNARRAY
#endif
template<class T> struct ECDynArray : std::vector<unsigned int> {
    ECDynArray(unsigned int n) : std::vector<unsigned int>(n) {}
    static T s_default;
    void VectorClear(char c);
    __forceinline unsigned int size() { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& at(unsigned int i) { if (i < size()) return (*this)[i]; return s_default; }
    __forceinline T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return *((T*)first + i); }
};
#endif

}
namespace Graphics {
class MaterialPassTemp;
class MaterialTechnique;

#if !defined(DAO_DECL_MATERIALTECHNIQUETEMP) || defined(MaterialTechniqueTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialTechniqueTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALTECHNIQUETEMP
#endif
class MaterialTechniqueTemp : public ::Graphics::MaterialBuilderTemp {
public:
    MaterialTechniqueTemp();
    virtual ~MaterialTechniqueTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void vf10();
    virtual void vf14();
    virtual void SetName(const std::wstring& name);
    virtual void AddPass(unsigned int child);
    std::wstring name;
    ECBase::ECDynArray<MaterialPassTemp*> passes;
    MaterialTechnique* unk34;
};
#endif

}
#pragma pop_macro("MaterialBuilderTemp")
