#pragma once

namespace std {
class wstring {
public:
    void operator=(const wstring& other);
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp();
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
    void SetName(const std::wstring& name);
    int unk4;
    std::wstring name;
};
}
