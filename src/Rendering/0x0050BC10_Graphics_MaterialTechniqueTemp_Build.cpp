#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class MaterialTechnique;

class MaterialPassTemp {
public:
    virtual ~MaterialPassTemp();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void* vf20();
};

class MaterialPass {
public:
    char pad0[0x34];
    MaterialTechnique* unk34;
    void* SetVertexShaderName(const std::wstring& name);
};

class MaterialTechnique : public MaterialPass {
public:
    char pad1[8];
    MaterialTechnique();
    void AddPass(void* pass);
    void Validate();
};

class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void vf0C();
    unsigned int kind;
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    void VectorClear(char c);
    __forceinline unsigned int size() { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& at(unsigned int i) { if (i < size()) return (*this)[i]; return s_default; }
    __forceinline T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(first + i); }
    struct iterator { T* p; __forceinline iterator(T* q) : p(q) {} __forceinline iterator operator+(unsigned int n) const { return iterator(p + n); } __forceinline T& operator*() const { return *p; } };
    __forceinline iterator begin() { return iterator(first); }
};
}

namespace Graphics {
class MaterialTechniqueTemp : public MaterialBuilderTemp {
public:
    void Build();
    std::wstring name;                                  // 0x08
    ECBase::ECDynArray<MaterialPassTemp*> passes;       // 0x24
    MaterialTechnique* unk34;                           // 0x34
};
}

// FUNCTION: 0x0050BC10
void Graphics::MaterialTechniqueTemp::Build()
{
    unk34 = new MaterialTechnique();
    unk34->SetVertexShaderName(name);
    unsigned int count = passes.size();
    for (unsigned int i = 0; i < count; ++i) {
        MaterialPassTemp* e = passes.at(i);
        unk34->AddPass(e->vf20());
        delete e;
    }
    passes.VectorClear(0);
    unk34->Validate();
}
