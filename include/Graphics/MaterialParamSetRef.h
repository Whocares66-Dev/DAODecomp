#pragma once

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    char storage[28];
};
}

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes(wchar_t** attributes) = 0;
    virtual void vf0C();
};

class MaterialParamSetRef : public MaterialBuilderTemp {
public:
    int unk4;
    std::wstring name;
    MaterialParamSetRef();
    virtual ~MaterialParamSetRef();
    virtual void Build();
    virtual void ReadAttributes(wchar_t** attributes);
};
}

