#pragma once
void __cdecl operator_delete(void* p) throw();
namespace std {

#if !defined(DAO_DECL_STRING) || defined(string) || defined(std) || defined(ECBase)
#if !defined(string) && !defined(std) && !defined(ECBase)
#define DAO_DECL_STRING
#endif
struct string { int x0; void* p; int x8, xc, x10, x14; unsigned cap; ~string() { if (cap >= 16) operator_delete(p); } };
#endif


#if !defined(DAO_DECL_WSTRING) || defined(wstring) || defined(std) || defined(ECBase)
#if !defined(wstring) && !defined(std) && !defined(ECBase)
#define DAO_DECL_WSTRING
#endif
struct wstring { int pad[7]; wstring(); wstring(const wchar_t*); ~wstring(); wstring& operator=(const wstring&); string FUN_004C3AE0(); };
#endif

}
namespace ECBase { 
#if !defined(DAO_DECL_ECSTRING) || defined(ECString) || defined(std) || defined(ECBase)
#if !defined(ECString) && !defined(std) && !defined(ECBase)
#define DAO_DECL_ECSTRING
#endif
class ECString { public: bool EqualsNoCase(const wchar_t*); };
#endif
 }
namespace Math { struct Matrix4x4f; struct Vector4f; struct Color4f; }
namespace Graphics {

#if !defined(DAO_DECL_MATERIALPARAM) || defined(MaterialParam) || defined(std) || defined(ECBase)
#if !defined(MaterialParam) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALPARAM
#endif
class MaterialParam { public: int pad[8]; int usage; };
#endif


#if !defined(DAO_DECL_MATERIALPARAMREF) || defined(MaterialParamRef) || defined(std) || defined(ECBase)
#if !defined(MaterialParamRef) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALPARAMREF
#endif
class MaterialParamRef { public: static MaterialParam* Create(const void*); };
#endif


#if !defined(DAO_DECL_MATERIALPARAMVECTOR4ARRAY) || defined(MaterialParamVector4Array) || defined(std) || defined(ECBase)
#if !defined(MaterialParamVector4Array) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALPARAMVECTOR4ARRAY
#endif
class MaterialParamVector4Array { public: static MaterialParam* Create(const void*); };
#endif


#if !defined(DAO_DECL_TEMPLATESHADERPARAM) || defined(TemplateShaderParam) || defined(std) || defined(ECBase)
#if !defined(TemplateShaderParam) && !defined(std) && !defined(ECBase)
#define DAO_DECL_TEMPLATESHADERPARAM
#endif
template<class T> class TemplateShaderParam { public: static MaterialParam* Create(const void*); };
#endif


#if !defined(DAO_DECL_MATERIALBUILDERTEMP) || defined(MaterialBuilderTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialBuilderTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALBUILDERTEMP
#endif
class MaterialBuilderTemp {
public:
 MaterialBuilderTemp(unsigned int);
 virtual ~MaterialBuilderTemp() {}
 virtual void Build() = 0;
 virtual void ReadAttributes(const wchar_t**) = 0;
 virtual unsigned GetKind();
 void SetName(const std::wstring&);

 int unk4;
};
#endif


#if !defined(DAO_DECL_MATERIALPASSTEMP) || defined(MaterialPassTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialPassTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALPASSTEMP
#endif
class MaterialPassTemp { public: void SetVertexShader(const std::wstring&); };
#endif


#if !defined(DAO_DECL_MATERIALINTERNALPARAMTEMP) || defined(MaterialInternalParamTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialInternalParamTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALINTERNALPARAMTEMP
#endif
class MaterialInternalParamTemp : public MaterialBuilderTemp {
public:
 MaterialInternalParamTemp();
 virtual ~MaterialInternalParamTemp();
 virtual void Build();
 virtual void ReadAttributes(const wchar_t**);
 virtual int GetParam();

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


 std::wstring a;
 std::wstring b;
 unsigned short stage, pad2b;
 std::wstring samplerName;
 MaterialParam* unk60;
 int unk64;
};
#endif

}
