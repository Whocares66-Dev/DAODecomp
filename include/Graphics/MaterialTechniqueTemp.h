#pragma once
#include <windows.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
struct wstring { int pad[7]; wstring(); wstring(const wchar_t*); ~wstring(); };
template<class T> struct vector {
    int proxy; T* first; T* last; T* end;
    vector(unsigned int n);
    ~vector() { _Tidy(); }
    void _Tidy() throw();
    void push_back(const T& v);
};
}
namespace ECBase {
template<class T> struct ECDynArray : std::vector<unsigned int> {
    ECDynArray(unsigned int n) : std::vector<unsigned int>(n) {}
    static T s_default;
    void VectorClear(char c);
    __forceinline unsigned int size() { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& at(unsigned int i) { if (i < size()) return (*this)[i]; return s_default; }
    __forceinline T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return *((T*)first + i); }
};
}
namespace Graphics {
class MaterialPassTemp;
class MaterialTechnique;
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void vf0C();
    unsigned int kind;
};
class MaterialTechniqueTemp : public MaterialBuilderTemp {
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
}
