namespace std { struct wstring { int pad[7]; }; }
namespace Graphics {
class MaterialSemantic;
class MaterialSemanticTemp {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual MaterialSemantic* vf18();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    int cap;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
    static T s_default;
    __forceinline unsigned Count() const { return this->size(); }
    __forceinline T* SlotAt(unsigned i) {
        if (i < this->size()) return &(*this)[i];
        return &s_default;
    }
};
}

namespace Graphics {
class Material {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void AddSemantic(MaterialSemantic* semantic);
    virtual void vf28(const std::wstring& name);
};

}
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* Get();
    T* object;
    unsigned weak;
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    virtual ~MaterialBuilderTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void vf0C();
    int unk4;
};
class MaterialTemp : public MaterialBuilderTemp {
public:
    virtual ~MaterialTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    ECBase::ECDynArray<Graphics::MaterialSemanticTemp*> semantics;
    std::wstring name;
    Multithreading::SynchSafePointer<Material> handle;
};
}

// FUNCTION: 0x0050B2E0
void Graphics::MaterialTemp::Build()
{
    unsigned i;
    unsigned count;
    Material* o = handle.Get();
    o->vf28(name);
    count = semantics.Count();
    for (i = 0; i < count; ++i) {
        MaterialSemantic* r = (*semantics.SlotAt(i))->vf18();
        Material* o2 = handle.Get();
        o2->AddSemantic(r);
    }
}


