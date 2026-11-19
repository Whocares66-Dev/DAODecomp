// Candidate for 0x005093D0 Graphics::MaterialParamTemp::CreateArt.

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    int pad[7];
    bool EqualsNoCase(const wchar_t* s);
};
}

namespace Graphics {

class MaterialBuilderTemp {
public:
    virtual ~MaterialBuilderTemp();
    virtual void Build() = 0;
    virtual void ReadAttributes() = 0;
    virtual void vf0C();
};

class MaterialParamTemp : public MaterialBuilderTemp {
public:
    char pad0[4];
    ECBase::ECString name08;
    std::wstring name24;
    std::wstring name40;
    int size;
    std::wstring name60;
    std::wstring name7C;
    unsigned short stage;
    std::wstring name9C;
    std::wstring usage;
    void* CreateArt();
};

class MaterialArtParameter {
public:
    virtual ~MaterialArtParameter();
    virtual void vf04();
    virtual void vf08();
    virtual void SetStage(unsigned short s);
    virtual void SetSamplerName(const std::wstring& v);
    virtual void SetDefault(const std::wstring& v);
    virtual void NoOp_4(const std::wstring& v);
    virtual void NoOp_4_1C(const std::wstring& v);
    virtual void Validate();
    void SetName(const std::wstring& name);
    int pad04[3];
    int field10;
};

class MaterialArtTexture : public MaterialArtParameter {
public:
    int pad[(0x34 - 0x14) / 4];
    MaterialArtTexture();
};

class MaterialArtFloat : public MaterialArtParameter {
public:
    int pad[(0x1c - 0x14) / 4];
    MaterialArtFloat();
};

class MaterialArtVector4f : public MaterialArtParameter {
public:
    int pad[(0x28 - 0x14) / 4];
    MaterialArtVector4f();
};

class MaterialArtMatrix4x4f : public MaterialArtParameter {
public:
    int pad[(0x60 - 0x14) / 4];
    MaterialArtMatrix4x4f();
};

}

// FUNCTION: 0x005093D0
void* Graphics::MaterialParamTemp::CreateArt()
{
    Graphics::MaterialArtParameter* result = 0;
    if (name08.EqualsNoCase(L"Texture")) {
        result = new Graphics::MaterialArtTexture();
    } else if (name08.EqualsNoCase(L"Float")) {
        result = new Graphics::MaterialArtFloat();
    } else if (name08.EqualsNoCase(L"Vector4f") || name08.EqualsNoCase(L"Vector4fArray")) {
        result = new Graphics::MaterialArtVector4f();
        result->field10 = size;
    } else if (name08.EqualsNoCase(L"Matrix4x4f")) {
        result = new Graphics::MaterialArtMatrix4x4f();
    } else {
        return 0;
    }
    if (result != 0) {
        result->SetSamplerName(name9C);
        result->SetStage(stage);
        result->SetName(name24);
        result->SetDefault(name40);
        result->NoOp_4(name60);
        result->NoOp_4_1C(name7C);
        result->Validate();
    }
    return result;
}
