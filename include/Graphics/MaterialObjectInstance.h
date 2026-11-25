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
    bool HasTextureParameters();  // 0x004F2990 (its material object's declared textures are not empty)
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
    void SetTextureParameterFromHandle(void*, void*);
    void CopyParametersFrom(MaterialObjectInstance* source);  // 0x004F5E30 (Object::TakeOverFrom 0x0054E180)

private:
    // The constructor allocates 0xE0 bytes; fields not used here remain untyped.
    int unk04[2];
    MaterialSemantic* semantic;  // +0x0C
    int unk10[0x34];
};

}
