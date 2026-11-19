namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Multithreading {
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int strongCount;
};

template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
    void* unk04;
    int unk08;
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialShader : public IMemoryFootprint {
public:
    MaterialShader(std::wstring* n, int kind);
    virtual bool Bind() = 0;
    virtual bool IsValid() = 0;
    virtual ~MaterialShader();
    int pad[0xb];
};

class MaterialVertexShader : public MaterialShader, public Multithreading::SynchSafePointerList<MaterialVertexShader> {
public:
    MaterialVertexShader(std::wstring* n);
    virtual ~MaterialVertexShader();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual bool Bind();
    virtual bool IsValid();
};
}

// FUNCTION: 0x004FD340
Graphics::MaterialVertexShader::MaterialVertexShader(std::wstring* n)
    : MaterialShader(n, 1)
{
    unk04 = 0;
}
