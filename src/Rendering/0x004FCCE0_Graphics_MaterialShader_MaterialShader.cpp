namespace std {
struct wstring {
    int pad[5];
    ~wstring();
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
    virtual void Bind() = 0;
    virtual void IsValid() = 0;
    virtual void GetTechnique();
    virtual ~MaterialShader();
};

// FUNCTION: 0x004FCCE0
MaterialShader::~MaterialShader() {}
}
