extern "C" void __cdecl _invalid_parameter_noinfo();
#include <new>

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};

template<class T> struct vector {
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned size() const { if (first == 0) return 0; return (unsigned)(last-first); }
    __forceinline T& ElementAt(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (first != 0) {
            if (i < size()) return ElementAt(i);
        }
        return s_default;
    }
};
}

namespace Graphics {
struct MaterialArtParameter;
struct MaterialParam {
    int pad[8];
    int unk20;
};

class MaterialPass {
public:
    MaterialPass();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    void* SetVertexShaderName(const std::wstring& name);
    void* SetPixelShaderName(const std::wstring& name);
    void LoadStateBlock(const std::wstring& name);
    void SetRequiredStreams(void* streams);
    void AddParameter(MaterialArtParameter* p);
    void AddBinding(MaterialParam* b);
    int pad[(0x114 - 4) / 4];
};

class MaterialPassTemp {
public:
    virtual void Build();
    void BuildPass();

    int pad0[8];                    // 0x04..0x23
    std::wstring vertexShader;      // 0x24
    std::wstring unk40;             // 0x40
    std::wstring unk5C;             // 0x5C
    std::wstring unk78;             // 0x78
    int unk94;
    std::vector<MaterialArtParameter*> arrA;   // 0x98
    int unkA4;
    std::vector<MaterialParam*> arrB;          // 0xA8
    int unkB4[4];
    int unkC4[4];
    int unkD4[5];
    MaterialPass* pass;                        // 0xE8
};
}

struct Stub {
    void NoOp_4(void* p);
};

// FUNCTION: 0x0050AF10
void Graphics::MaterialPassTemp::BuildPass()
{
    this->pass = new MaterialPass();
    Stub* s = (Stub*)this->pass;
    s->NoOp_4(&this->pad0[1]);
    this->pass->SetVertexShaderName(this->vertexShader);
    this->pass->SetPixelShaderName(this->unk40);
    this->pass->LoadStateBlock(this->unk5C);
    this->pass->SetRequiredStreams(this->unkB4);

    unsigned count;
    if (this->arrA.first == 0)
        count = 0;
    else
        count = (unsigned)(this->arrA.last - this->arrA.first);
    for (unsigned i = 0; i < count; ++i) {
        this->pass->AddParameter(arrA[i]);
    }

    if (this->arrB.first == 0)
        count = 0;
    else
        count = (unsigned)(this->arrB.last - this->arrB.first);
    for (unsigned i = 0; i < count; ++i) {
        if (arrB[i]->unk20 != 0) this->pass->AddBinding(arrB[i]);
    }

    this->pass->vf10();
}
