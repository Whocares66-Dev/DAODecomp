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
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void vf0C();
};

class MaterialTemp : public MaterialBuilderTemp {
public:
    virtual void SetName(const std::wstring& n);
    virtual void AddSemantic(unsigned int child);
    virtual void GetMaterial();
    virtual ~MaterialTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
};
}

// FUNCTION: 0x00508D60
void Graphics::MaterialTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetName(std::wstring(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}
