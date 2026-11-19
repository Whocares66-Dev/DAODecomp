namespace std {
struct wstring {
    int pad[5];
    wstring(const wstring& other);
    ~wstring();
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual int slot7();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialShader : public Graphics::IMemoryFootprint {
public:
    std::wstring name;
    int pad18[2];
    int field20;
    int pad24;
    unsigned char flag28;
    int serial2c;
    static int s_nextSerial;
    MaterialShader(std::wstring* n, int kind);
    virtual void Bind() = 0;
    virtual void IsValid() = 0;
    virtual void GetTechnique();
    virtual ~MaterialShader();
};

// FUNCTION: 0x0050D8F0
MaterialShader::MaterialShader(std::wstring* n, int kind) : name(*n) {
    flag28 = 1;
    serial2c = s_nextSerial;
    s_nextSerial = s_nextSerial + 1;
    field20 = D3DDriver::D3DGraphicsDriverManager::Get()->slot7();
}
}
