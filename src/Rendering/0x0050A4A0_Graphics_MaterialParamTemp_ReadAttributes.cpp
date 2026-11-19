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
    virtual ~MaterialBuilderTemp();
    void SetName(const std::wstring& name);
};

class MaterialPassTemp {
public:
    void SetPixelShader(const std::wstring& value);
    void SetVertexShader(const std::wstring& value);
};

class MaterialParamTemp : public MaterialBuilderTemp {
public:
    char pad0[0x5C - 4];
    int size;
    virtual void ReadAttributes(wchar_t** attributes);
    void SetStage(const std::wstring& value);
    void SetSize(const std::wstring& value);
    void SetSamplerName(const std::wstring& value);
    void SetUsage(const std::wstring& v);
    void SetMin(const std::wstring& v);
    void SetMax(const std::wstring& value);
};
}

// FUNCTION: 0x0050A4A0
void Graphics::MaterialParamTemp::ReadAttributes(wchar_t** attributes)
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
        else if (_wcsicmp(attributes[i], L"Default") == 0) {
            ((MaterialPassTemp*)this)->SetPixelShader(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Stage") == 0) {
            SetStage(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"SamplerName") == 0) {
            SetSamplerName(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Min") == 0) {
            SetMin(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Max") == 0) {
            SetMax(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Usage") == 0) {
            SetUsage(std::wstring(attributes[i + 1]));
        }
        else if (_wcsicmp(attributes[i], L"Size") == 0) {
            SetSize(std::wstring(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}
