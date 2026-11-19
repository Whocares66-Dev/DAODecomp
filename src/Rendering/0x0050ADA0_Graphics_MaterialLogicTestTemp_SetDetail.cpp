int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

class String {
public:
    int unk0;
    wchar_t* ptr4;
    int pad8[3];
    unsigned int size;
    unsigned int res;
};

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
    virtual void ReadAttributes();
    void SetShaderModel(const void* value);
    void SetDetail(String* value);
    int unk8;
};

}

// FUNCTION: 0x0050ADA0
void Graphics::MaterialLogicTestTemp::SetDetail(String* value)
{
    wchar_t* string1;
    if (value->res >= 8) {
        string1 = value->ptr4;
    } else {
        string1 = (wchar_t*)((char*)value + 4);
    }
    if ((unk8 & 2) == 0) {
        if (_wcsicmp(string1, L"HIGH") == 0) {
            unk8 = unk8 | 4;
            return;
        }
        if (_wcsicmp(string1, L"MEDIUM") == 0) {
            unk8 = unk8 | 8;
            return;
        }
        if (_wcsicmp(string1, L"LOW") == 0) {
            unk8 = unk8 | 0x10;
        }
    }
}
