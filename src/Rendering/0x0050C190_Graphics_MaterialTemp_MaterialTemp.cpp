extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template <class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    T& operator[](unsigned int i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};

struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
    void* object;
    unsigned int weak;
    SynchSafePointer(void* obj);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

class Core {
public:
    void VectorClear(char clear);
};

namespace Graphics {
class MaterialSemanticTemp {
public:
    virtual ~MaterialSemanticTemp();
};
}

namespace ECBase {
template <class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& At(unsigned int idx)
    {
        if (idx < this->size())
            return (*this)[idx];
        return s_default;
    }
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual void vf0C();
    int unk4;
};

class MaterialTemp : public MaterialBuilderTemp {
public:
    MaterialTemp(Multithreading::SynchSafePointer<int> material);
    virtual void SetName(const std::wstring& n);
    virtual void AddSemantic(unsigned int child);
    virtual void GetMaterial();
    virtual ~MaterialTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    ECBase::ECDynArray<Graphics::MaterialSemanticTemp*> semantics;
    std::wstring name;
    Multithreading::SynchSafePointer<int> handle;
};
}

// FUNCTION: 0x0050C190
Graphics::MaterialTemp::~MaterialTemp()
{
    unsigned int i = semantics.size();
    while (i != 0) {
        --i;
        delete semantics.At(i);
        semantics.At(i) = 0;
    }
    ((Core*)&semantics)->VectorClear(0);
}
