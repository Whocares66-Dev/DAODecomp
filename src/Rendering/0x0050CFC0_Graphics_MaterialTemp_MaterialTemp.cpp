namespace std {
template <class T>
struct vector {
    int pad[4];
    vector(unsigned int n);
    ~vector();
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

class ResourceHandle {
public:
    ResourceHandle& operator=(const Multithreading::SynchSafePointer<int>& other);
};

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() { unk4 = 0; }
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
    std::vector<unsigned int> semantics;
    std::wstring name;
    Multithreading::SynchSafePointer<int> handle;
};
}

// FUNCTION: 0x0050CFC0
Graphics::MaterialTemp::MaterialTemp(Multithreading::SynchSafePointer<int> material)
    : MaterialBuilderTemp(1), semantics(0), name(), handle(0)
{
    ((ResourceHandle*)&handle)->operator=(material);
}
