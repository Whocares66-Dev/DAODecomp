#pragma once
namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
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
    int unk4;
};
class MaterialEffectParamTemp : public MaterialBuilderTemp {
public:
    MaterialEffectParamTemp();
    virtual void vf10();
    virtual ~MaterialEffectParamTemp();
    virtual void Build();
    virtual void ReadAttributes(wchar_t** attributes);
    void vf0C();
    void SetEffectID(const std::wstring& value);
    void SetResourceID(const std::wstring& value);
    void SetStage(void* value);
    void SetStage(const std::wstring& value);
    void SetSamplerName(const std::wstring& value);
    std::wstring unk08;
    std::wstring unk24;
    std::wstring unk40;
    std::wstring effectID;
    std::wstring unk78;
    unsigned short unk94;
    unsigned short pad96;
    std::wstring samplerName;
    int unkB4;
    int unkB8;
    int unkBC;
};
}
