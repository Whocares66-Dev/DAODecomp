#pragma once
#include "Graphics/IMemoryFootprint.h"
namespace ECBase { class ECString; }
namespace Graphics {
class MaterialSemantic;
class MaterialParameterBlock;
class MaterialObjectInstance : public IMemoryFootprint {
public:
    template<class T> class IParameterValueProvider {
    public:
        virtual ~IParameterValueProvider();
        virtual void* Get() = 0;
        virtual void Set(const T* value) = 0;
        // The executable has a third pure virtual method at vftable offset 0x0C.
        virtual void unk0C() = 0;
    };
    virtual ~MaterialObjectInstance();
    virtual void GetMemoryFootprint(int*, int*);
    virtual bool Render(void*, void*, void*);
    virtual void VisitResources(void*);
    bool SelectSemantic(void* name);
    void SetSemanticOverride(void* material, int clearAfterRender);  // 0x004F2810
    bool IsValid() const;
    MaterialSemantic* GetSemantic() const;
    MaterialSemantic* FindSemantic(const ECBase::ECString& name);
    float* GetFloatParameter(void*);
    float* GetVector4Parameter(void*);
    void* GetTextureParameter(void*);
    void SetFloatParameter(void*, float*, bool);
    void SetParameter(void* name, void* value, int byRef);
    void SetMaterialObject(void* objectHandle);
    void* GetVector4ArrayParameter(void* name);
    void SetVector4ArrayParameter(void* name, void* values, bool);
    bool RenderPasses(void*, void*, void*, MaterialParameterBlock*, unsigned);  // 0x004F4AC0
    // 0x004F5CE0 (ret 8 at 0x004F5D77): both strings by address; AnimBase::ResetGore 0x00A60E50, AnimBaseWield::LoadWeapon
    // 0x00A672F0 and AnimBase::SetHeraldryMap 0x00A60D50 pass ECStrings (a literal's ECString temporary for the name)
    void SetTextureParameter(const ECBase::ECString& name, const ECBase::ECString& resourceName);
    void SetTextureParameterFromHandle(void*, void*);
    // 0x004F5CE0 (ret 8): the name to MaterialParameterNames::GetOrAddId, the resource name to TextureManager::Load
    // 0x00845D80, the loaded texture into the texture-parameter map at +0x4C
    void SetTextureParameter(const ECBase::ECString& name, const ECBase::ECString& resourceName);
    void CopyParametersFrom(MaterialObjectInstance* source);  // 0x004F5E30 (Object::TakeOverFrom 0x0054E180)
    void* ResolveShader();  // 0x0046F6D0 (ecx only: follows inst44 to the last instance, then its technique)

private:
    // The constructor allocates 0xE0 bytes; fields not used here remain untyped.
    int unk04[2];
public:
    MaterialSemantic* semantic;  // +0x0C
private:
    int unk10[0xB];
public:
    // structs.csv: Renderer::SOMaterialSort::Less 0x0046F78F reads +0x3C and 0x0046F77F +0x44
    MaterialSemantic* sem3c;     // +0x3C
private:
    int unk40;
public:
    MaterialObjectInstance* inst44;  // +0x44
private:
    int unk48[0x26];
};
typedef char MaterialObjectInstance_size[sizeof(MaterialObjectInstance) == 0xE0 ? 1 : -1];

}
