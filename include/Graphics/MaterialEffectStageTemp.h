#pragma once
namespace std {
struct wstring {
    int unk0;
    int unk4;
    wstring();
    ~wstring();
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    void Assign(const wchar_t* s);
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
    int unk4;
};
class MaterialEffectStageTemp : public MaterialBuilderTemp {
public:
    MaterialEffectStageTemp();
    virtual ~MaterialEffectStageTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    ECBase::ECString name;
    char unk10[0x14];
};
}

