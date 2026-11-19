namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};

template<class T>
struct vector {
    int pad[4];
    vector(unsigned int n);
    ~vector();
    void push_back(const T& v);
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void vf0C();
    unsigned int kind;
};

class MaterialTechniqueTemp : public MaterialBuilderTemp {
public:
    MaterialTechniqueTemp();
    virtual void vf10();
    virtual void vf14();
    virtual void SetName(const std::wstring& name);
    virtual void AddPass(unsigned int child);
    virtual ~MaterialTechniqueTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t** attributes);
    std::wstring name;                 // 0x08
    std::vector<unsigned int> passes;  // 0x24
    int unk34;                         // 0x34
};
}

// FUNCTION: 0x00508FD0
void Graphics::MaterialTechniqueTemp::ReadAttributes(const wchar_t** attributes)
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
