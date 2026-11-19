namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace Graphics {
class MaterialBuilderTemp {
public:
    virtual ~MaterialBuilderTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void vf0C();
};

class MaterialPassTemp : public MaterialBuilderTemp {
public:
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void SetName(const std::wstring& n);
    virtual void SetVertexShader(const std::wstring& value);
    virtual void SetPixelShader(const std::wstring& value);
    virtual void SetEffectID(const std::wstring& id);
    virtual void AddParam(void* p);
    virtual void AddInternalParam(void* p);
    virtual void AddRequiredStream(const std::wstring& name);
    virtual ~MaterialPassTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);

    int pad0[8];                 // 0x04..0x23
    std::wstring vertexShader;   // 0x24
    std::wstring unk40;          // 0x40
    std::wstring unk5C;          // 0x5C
    std::wstring unk78;          // 0x78
};
}

// FUNCTION: 0x00509090
void Graphics::MaterialPassTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetName(std::wstring(attributes[i + 1]));
        } else if (_wcsicmp(attributes[i], L"PixelShader") == 0) {
            SetPixelShader(std::wstring(attributes[i + 1]));
        } else if (_wcsicmp(attributes[i], L"VertexShader") == 0) {
            SetVertexShader(std::wstring(attributes[i + 1]));
        } else if (_wcsicmp(attributes[i], L"State") == 0) {
            SetEffectID(std::wstring(attributes[i + 1]));
        } else if (_wcsicmp(attributes[i], L"Effect") == 0) {
            std::wstring effect(attributes[i + 1]);
            unk78 = effect;
        }
        i += 2;
    } while (attributes[i] != 0);
}
