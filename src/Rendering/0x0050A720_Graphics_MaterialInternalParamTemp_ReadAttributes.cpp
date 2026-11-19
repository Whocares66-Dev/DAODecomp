namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp() {}
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
    void SetName(const std::wstring& name);
};

class MaterialPassTemp {
public:
    void SetVertexShader(const std::wstring& value);
};

class MaterialInternalParamTemp : public MaterialBuilderTemp {
public:
    int pad0[1];
    std::wstring a;
    int pad1[3];
    std::wstring b;
    int pad2[3];
    unsigned short stage;
    unsigned short pad2b;
    std::wstring samplerName;
    int pad3[3];
    int unk60;
    MaterialInternalParamTemp();
    virtual void GetParam();
    virtual ~MaterialInternalParamTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    void SetUsage(const std::wstring& value);
    void SetStage(const std::wstring& value);
    void SetSamplerName(const std::wstring& value);
};
}

// FUNCTION: 0x0050A720
void Graphics::MaterialInternalParamTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            ((MaterialPassTemp*)this)->SetVertexShader(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Type") == 0) {
            SetName(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Stage") == 0) {
            SetStage(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"SamplerName") == 0) {
            SetSamplerName(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Usage") == 0) {
            SetUsage(std::wstring(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}
