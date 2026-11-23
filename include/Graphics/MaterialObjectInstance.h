#pragma once
#include "Graphics/IMemoryFootprint.h"
namespace ECBase { class ECString; }
namespace Graphics {
class MaterialSemantic;
class MaterialObjectInstance : public IMemoryFootprint {
public:
    template<class T> class IParameterValueProvider;
    virtual ~MaterialObjectInstance();
    virtual void GetMemoryFootprint(int*, int*);
    virtual bool Render(void*, void*, void*);
    virtual void VisitResources(void*);
    bool SelectSemantic(void* name);
    bool IsValid() const;
    MaterialSemantic* GetSemantic() const;
    MaterialSemantic* FindSemantic(const ECBase::ECString& name);
    float* GetFloatParameter(void*);
    float* GetVector4Parameter(void*);
    void* GetTextureParameter(void*);
    void SetFloatParameter(void*, float*, bool);
    void SetParameter(void*, float*, int);
    void SetTextureParameterFromHandle(void*, void*);

private:
    // The constructor allocates 0xE0 bytes; fields not used here remain untyped.
    int unk04[2];
    MaterialSemantic* semantic;  // +0x0C
    int unk10[0x34];
};

}
