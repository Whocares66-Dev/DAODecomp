// Candidate for 0x0050AB90 Graphics::MaterialParamTemp::~MaterialParamTemp.

namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    virtual ~MaterialBuilderTemp() {}
    virtual void* Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
};

class MaterialParamTemp : public MaterialBuilderTemp {
public:
    char pad0[4];
    std::wstring name08;
    std::wstring name24;
    std::wstring name40;
    int pad5C;
    std::wstring name60;
    std::wstring name7C;
    unsigned short stage;
    std::wstring name9C;
    std::wstring usage;
    virtual ~MaterialParamTemp();
    virtual void* Build();
    virtual void ReadAttributes();
    virtual void GetParam();
};
}

// FUNCTION: 0x0050AB90
Graphics::MaterialParamTemp::~MaterialParamTemp()
{
}
