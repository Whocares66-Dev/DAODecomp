#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    virtual ~MaterialBuilderTemp();
    virtual void* Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
    MaterialBuilderTemp(unsigned int kind);
};

class MaterialParamTemp : public MaterialBuilderTemp {
public:
    char pad0[4];
    std::wstring name08;
    std::wstring name24;
    std::wstring name40;
    int size;
    std::wstring name60;
    std::wstring name7C;
    unsigned short stage;
    std::wstring name9C;
    std::wstring usage;
    int pad_D4;
    MaterialParamTemp();
    virtual ~MaterialParamTemp();
    virtual void* Build();
    virtual void ReadAttributes();
    virtual void GetParam();
};
}

// FUNCTION: 0x0050AA90
Graphics::MaterialParamTemp::MaterialParamTemp() : MaterialBuilderTemp(0x20)
{
    stage = 0xffff;
    size = 1;
    reinterpret_cast<ECBase::ECString*>(&name60)->Assign(L"-10000");
    reinterpret_cast<ECBase::ECString*>(&name7C)->Assign(L"10000");
    reinterpret_cast<ECBase::ECString*>(&name40)->Assign(L"");
    pad_D4 = 0;
}
