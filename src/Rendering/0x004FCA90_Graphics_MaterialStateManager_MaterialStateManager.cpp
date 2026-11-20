namespace Graphics {
struct MaterialState;
}

namespace Multithreading {
template <class T>
struct SynchSafePointer {
    int raw;
    int raw2;
    SynchSafePointer() {}
    SynchSafePointer(void* object);
    ~SynchSafePointer() { Release(); }
    void Release();
    void operator=(const SynchSafePointer& p);
};
}

namespace std {
template <class T>
struct vector {
    vector(int a);
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int vf1C();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialStateManager : public IMemoryFootprint {
public:
    MaterialStateManager();
    virtual void PurgeExpired();
    virtual ~MaterialStateManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    Multithreading::SynchSafePointer<MaterialState> FindOrLoad(void* name);
    void LoadDefaults();
    static int s_defaultStateName;
    std::vector<Multithreading::SynchSafePointer<Graphics::MaterialState>> IMemoryFootprint_data;
    Multithreading::SynchSafePointer<Graphics::MaterialState> sp14;
    Multithreading::SynchSafePointer<Graphics::MaterialState> sp1c;
    int unk24;
    int unk28;
    int pad2C[(0x5F0 - 0x2C) / 4];
    unsigned char unk5F0;
};
}

// FUNCTION: 0x004FCA90
Graphics::MaterialStateManager::MaterialStateManager()
    : IMemoryFootprint_data(0), sp14(0), sp1c(0)
{
    unk24 = -1;
    unk5F0 = 0;
    unk28 = D3DDriver::D3DGraphicsDriverManager::Get()->vf1C();
    if (unk28 != 0) {
        sp14 = FindOrLoad(&s_defaultStateName);
        LoadDefaults();
    }
}
