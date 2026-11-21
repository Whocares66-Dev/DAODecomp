void __cdecl operator_delete(void* p) throw();
namespace std {
struct string {
 int x0; void* p; int x8, xc, x10, x14; unsigned cap;
 ~string() { if (cap >= 16) operator_delete(p); }
};
struct wstring {
    int pad[7];
    wstring() {}
    ~wstring();
    string FUN_004C3AE0();
};
}

void __cdecl operator_delete(void* p) throw();

namespace ECBase {
struct ECString {
    bool EqualsNoCase(const wchar_t* s);
};
}

namespace Math {
struct Matrix4x4f;
struct Vector4f;
struct Color4f;
}

namespace Graphics {
class MaterialParam { public: int pad[8]; int usage; };
class MaterialTextureParam;

template<class T> class TemplateShaderParam {
public:
    static MaterialParam* Create(const void* name);
};

class MaterialParamVector4Array {
public:
    static MaterialParam* Create(const void* name);
};

class MaterialParamRef {
public:
    static MaterialParam* Create(const void* name);
};

class MaterialTextureParam : public MaterialParam {
public:
    static MaterialTextureParam* Create(void* name, void* samplerName, unsigned short stage);
};

class MaterialInternalParamTemp {
public:
    int pad0[2];
    std::wstring a;
    std::wstring b;
    unsigned short stage;
    unsigned short pad2b;
    std::wstring samplerName;
    int unk60;
    int unk64;
    MaterialParam* CreateParam();
    __forceinline MaterialParam* CreateNonTexture() {
    if (((ECBase::ECString*)&a)->EqualsNoCase(L"Matrix4x4f")) {
        return Graphics::TemplateShaderParam<Math::Matrix4x4f>::Create(&b);
    }
    else if (((ECBase::ECString*)&a)->EqualsNoCase(L"InternalDataReference")) {
        return Graphics::MaterialParamRef::Create(&b);
    }
    else if (((ECBase::ECString*)&a)->EqualsNoCase(L"Float")) {
        return Graphics::TemplateShaderParam<float>::Create(&b);
    }
    else if (((ECBase::ECString*)&a)->EqualsNoCase(L"Color4f")) {
        return Graphics::TemplateShaderParam<Math::Color4f>::Create(&b);
    }
    else if (((ECBase::ECString*)&a)->EqualsNoCase(L"Vector4f")) {
        return Graphics::TemplateShaderParam<Math::Vector4f>::Create(&b);
    }
    else if (((ECBase::ECString*)&a)->EqualsNoCase(L"Vector4fArray")) {
        return Graphics::MaterialParamVector4Array::Create(&b);
    }
    else {
        return 0;
    }
    }

};
}

struct TmpStr {
    int x0;
    void* p;
    int x8;
    int xc;
    int x10;
    int x14;
    unsigned cap;
    TmpStr() {}
    ~TmpStr() {
        if (cap >= 16) operator_delete(p);
    }
};

// FUNCTION: 0x0050B360
Graphics::MaterialParam* Graphics::MaterialInternalParamTemp::CreateParam()
{
    MaterialParam* pMVar2;
    if (((ECBase::ECString*)&a)->EqualsNoCase(L"Texture")) {
        pMVar2 = Graphics::MaterialTextureParam::Create(&b, &samplerName.FUN_004C3AE0(), stage);
    }
    else { pMVar2 = CreateNonTexture(); }
    MaterialParam* r = pMVar2;
    if (r != 0) {
        r->usage = unk64;
    }
    return r;
}

