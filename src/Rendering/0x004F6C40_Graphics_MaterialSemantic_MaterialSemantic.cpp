namespace std {
class wstring {
public:
    ~wstring();
    int pad[6];
};
}

namespace Graphics {
class Footprint {
public:
    virtual ~Footprint();
};

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialSemantic : public IMemoryFootprint {
public:
    virtual ~MaterialSemantic();
    virtual void GetMemoryFootprint(int* first, int* second);
    static int s_nextInstanceId;
    std::wstring name;
    int pad1;
    Footprint* unk20;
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

// FUNCTION: 0x004F6C40
Graphics::MaterialSemantic::~MaterialSemantic()
{
    if (unk20) {
        delete unk20;
        unk20 = 0;
    }
}
