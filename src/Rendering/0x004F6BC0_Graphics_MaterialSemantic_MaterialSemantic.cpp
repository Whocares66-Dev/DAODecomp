namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
private:
    int bx[4];
    unsigned int mysize;
    unsigned int myres;
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialSemantic : public IMemoryFootprint {
public:
    MaterialSemantic();
    virtual ~MaterialSemantic();
    virtual void GetMemoryFootprint(int* a, int* b);
    static int s_nextInstanceId;
    std::wstring name;
    int pad1;
    int unk20;
    int unk24;
    int instanceId;
    int unk2C;
    unsigned int categoriesLow;
    unsigned int categoriesHigh;
    bool unk38;
    unsigned char pad39[3];
    int id;
};
}

// FUNCTION: 0x004F6BC0
Graphics::MaterialSemantic::MaterialSemantic()
{
    unk38 = true;
    unk20 = 0;
    unk24 = 0;
    instanceId = s_nextInstanceId;
    categoriesLow = 0;
    categoriesHigh = 0;
    id = -1;
    s_nextInstanceId += unk38;
}
