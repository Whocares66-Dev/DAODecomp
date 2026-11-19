namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace Graphics {
class MaterialPassTemp {
public:
    void SetPixelShader(const std::wstring& value);
    void SetVertexShader(const std::wstring& value);
};

class MaterialBuilderTemp {
public:
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
    int unk4;
};

class MaterialEffectParamTemp : public MaterialBuilderTemp {
public:
    virtual void vf10();
    virtual ~MaterialEffectParamTemp();
    virtual void Build();
    virtual void ReadAttributes(wchar_t** attributes);
    void vf0C();
    void SetEffectID(const std::wstring& value);
    void SetResourceID(const std::wstring& value);
    void SetStage(const std::wstring& value);
    void SetSamplerName(const std::wstring& value);
    std::wstring unk08;
    std::wstring unk24;
    std::wstring unk40;
    std::wstring effectID;
    std::wstring unk78;
    int pad94;
    std::wstring unk98;
};
}

// FUNCTION: 0x0050A8C0
void Graphics::MaterialEffectParamTemp::ReadAttributes(wchar_t** attributes)
{
    int i = 0;
    while (attributes[i] != 0) {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            ((MaterialPassTemp*)this)->SetVertexShader(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Stage") == 0) {
            SetStage(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"SamplerName") == 0) {
            SetSamplerName(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"EffectName") == 0) {
            ((MaterialPassTemp*)this)->SetPixelShader(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"EffectID") == 0) {
            SetEffectID(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"ResourceID") == 0) {
            SetResourceID(std::wstring(attributes[i + 1]));
        }
        i += 2;
    }
}
