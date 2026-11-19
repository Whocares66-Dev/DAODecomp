namespace std {
class wstring {
public:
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
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
};

class MaterialLogicTemp : public MaterialBuilderTemp {
public:
    virtual void vf10();
    virtual void vf14();
    virtual void SetName(const std::wstring& n);
    virtual void SetTechnique(void* child);
    virtual void AddPass();
    virtual void AddTestFlags(unsigned int flags);
    virtual ~MaterialLogicTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
};
}

// FUNCTION: 0x00508F10
void Graphics::MaterialLogicTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Note") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetName(std::wstring(attributes[i + 1]));
        }
        i += 2;
    } while (attributes[i] != 0);
}
