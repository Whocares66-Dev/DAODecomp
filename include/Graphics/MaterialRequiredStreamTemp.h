#pragma once

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual void vf0C();
};

class MaterialRequiredStreamTemp : public MaterialBuilderTemp {
public:
    int unk4;
    std::wstring name;
    MaterialRequiredStreamTemp();
    virtual void vf10();
    virtual void SetName(const std::wstring& s);
    virtual ~MaterialRequiredStreamTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
};
}
