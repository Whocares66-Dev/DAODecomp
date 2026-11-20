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
    int unk4;
};

class MaterialLogicTestTemp : public MaterialBuilderTemp {
public:
    MaterialLogicTestTemp();
    virtual void vf10();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    void SetShaderModel(const std::wstring& value);
    void SetDetail(const std::wstring& value) throw();
    int unk8;
};
}

// FUNCTION: 0x0050B1E0
void Graphics::MaterialLogicTestTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"ShaderModel") == 0) {
            SetShaderModel(std::wstring(attributes[i + 1]));
        }
        if (_wcsicmp(attributes[i], L"Detail") == 0) {
            SetDetail(std::wstring(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}
