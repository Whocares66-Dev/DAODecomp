namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
template <class T>
class vector {
public:
    void* first;
    void* last;
    void* end;
    vector(int dummy = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase() {}
    virtual bool IsUnreferenced() { return false; }
    int strongCount;
};

template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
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
    Material();
    virtual ~Material();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void FindSemanticByName();
    virtual void vf1C();
    virtual void vf20();
    virtual void AddSemantic();
    virtual void vf28();
    virtual bool SetDefaultSemantic(void* semantic);
    virtual void Validate();
    virtual void DeleteSemantics();
    std::vector<void*> unk8;
    int unk14;
    int unk18;
    std::wstring unk1C;
    bool unk38;
    int serial;
    static int s_nextSerial;
};
}

int Graphics::Material::s_nextSerial;

// FUNCTION: 0x00503780
Graphics::Material::Material() : Multithreading::SynchSafePointerListBase(), unk18(0) {
    unk38 = true;
    serial = s_nextSerial++;
}
