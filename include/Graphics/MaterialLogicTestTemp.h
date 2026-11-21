#pragma once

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
}

class String {
public:
    int WideToLong();
    int unk0;
    wchar_t* ptr4;
    int pad8[3];
    unsigned int size;
    unsigned int res;
};

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Graphics {
class MaterialLogicTestTemp : public Graphics::MaterialBuilderTemp {
public:
    virtual void Build();  /* override slot 1, not yet matched, named after Graphics::MaterialEffectParamTemp::Build */
    virtual void ReadAttributes(const wchar_t** attributes);  // override slot 2, matched, 0x0050B1E0
    virtual void vf10();  /* new slot 4, not yet matched */
    MaterialLogicTestTemp();
    void SetShaderModel(const void* value);
    void SetDetail(String* value);
    void SetShaderModel(const std::wstring& value);
    void SetDetail(const std::wstring& value) throw();
    int unk8;  // +0x8 own, 4 files
};
}


