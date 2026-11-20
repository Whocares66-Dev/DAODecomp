extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};

template<class T>
struct vector {
    int proxy;
    T* first;
    T* last;
    T* end;
    void _Tidy() throw();
};
}

namespace ECBase {
template<class T>
struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;
    ~ECDynArray() { ((std::vector<void*>*)this)->_Tidy(); }
    __forceinline unsigned int size() { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& at(unsigned int i) { if (i < size()) return (*this)[i]; return s_default; }
    __forceinline T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return *(first + i); }
};
}

namespace Graphics {
class MaterialPassTemp {
public:
    virtual ~MaterialPassTemp();
};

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
    virtual void vf10();
    virtual void vf14();
    virtual void SetName(const wchar_t* name);
    virtual void AddPass(unsigned int child);
    virtual ~MaterialTechniqueTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    std::wstring name;                                 // 0x08
    ECBase::ECDynArray<Graphics::MaterialPassTemp*> passes;   // 0x24
    int unk34;                                         // 0x34
};
}

// FUNCTION: 0x0050B8C0
Graphics::MaterialTechniqueTemp::~MaterialTechniqueTemp()
{
    unsigned int n = passes.size();
    for (unsigned int i = 0; i < n; ++i) {
        Graphics::MaterialPassTemp* p = passes.at(i);
        delete p;
    }
}
