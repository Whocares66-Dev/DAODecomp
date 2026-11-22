#pragma once
void __cdecl operator_delete(void* p) throw();
namespace std {
struct string { int x0; void* p; int x8, xc, x10, x14; unsigned cap; ~string() { if (cap >= 16) operator_delete(p); } };
struct wstring { int pad[7]; wstring(); wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); string FUN_004C3AE0(); };
}
namespace ECBase { class ECString { public: bool EqualsNoCase(const wchar_t*); }; }
namespace Math { struct Matrix4x4f; struct Vector4f; struct Color4f; }
namespace Graphics {
class MaterialParam { public: int pad[8]; int usage; };
class MaterialParamRef { public: static MaterialParam* Create(const void*); };
class MaterialParamVector4Array { public: static MaterialParam* Create(const void*); };
template<class T> class TemplateShaderParam { public: static MaterialParam* Create(const void*); };
class MaterialBuilderTemp {
public:
 MaterialBuilderTemp(unsigned int);
 virtual ~MaterialBuilderTemp() {}
 virtual void Build() = 0;
 virtual void ReadAttributes() = 0;
 virtual void vf0C();
 void SetName(const std::wstring&);
};
class MaterialPassTemp { public: void SetVertexShader(const std::wstring&); };
class MaterialInternalParamTemp : public MaterialBuilderTemp {
public:
 MaterialInternalParamTemp();
 virtual ~MaterialInternalParamTemp();
 virtual void Build();
 virtual void ReadAttributes();
 virtual int GetParam();
 void ReadAttributes(const wchar_t**);
 void SetUsage(ECBase::ECString&);
 void SetUsage(const std::wstring&);
 void SetStage(const void*);
 void SetStage(const std::wstring&);
 void SetSamplerName(const std::wstring&);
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

 int pad0;
 std::wstring a;
 std::wstring b;
 unsigned short stage, pad2b;
 std::wstring samplerName;
 MaterialParam* unk60;
 int unk64;
};
}
