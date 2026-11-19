// Candidate for 0x00503860 Graphics::Material::~Material.

namespace std {
class wstring {
public:
    ~wstring();
};
template <class T>
class vector {
public:
    void* first;
    void* last;
    void* end;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
class SynchSafePointerListBase {
public:
    virtual ~SynchSafePointerListBase() {}
    virtual bool IsUnreferenced() { return false; }
    int strongCount;
};

template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    ~SynchSafePointerList();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class Material : public Multithreading::SynchSafePointerList<Material>, public IMemoryFootprint {
public:
    virtual ~Material();
    void DeleteSemantics();
    virtual void GetMemoryFootprint(int* a, int* b);
    std::vector<void*> unk8;
    int unk14[2];
    std::wstring unk1C;
};
}

// FUNCTION: 0x00503860
Graphics::Material::~Material() {
    DeleteSemantics();
}
