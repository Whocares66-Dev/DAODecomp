namespace std {
class wstring {
public:
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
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
};

class MaterialParamSetRef : public Graphics::MaterialBuilderTemp {
public:
    int unk4;
    std::wstring name;
    MaterialParamSetRef();
    virtual ~MaterialParamSetRef();
    virtual void Build();
    virtual void ReadAttributes(wchar_t** attributes);
};

// FUNCTION: 0x0050A250
void MaterialParamSetRef::ReadAttributes(wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] != 0) {
        do {
            if (_wcsicmp(attributes[i], L"Ref") == 0) {
                ((ECBase::ECString*)&name)->Assign(attributes[i + 1]);
            }
            i += 2;
        } while (attributes[i] != 0);
    }
}
}
