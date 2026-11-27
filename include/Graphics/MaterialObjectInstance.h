#pragma once
// Graphics::MaterialObjectInstance, from the exe: 0xE0 bytes (0x004F7A45 push 0xE0 before the constructor 0x004F5080),
// vftable 0x00AF2800 (slots: scalar deleting destructor 0x004F5700, GetMemoryFootprint 0x004F2D80, Render 0x004F5840,
// VisitResources 0x004F2C50). Fields: the address library's structs.csv and the constructor 0x004F5080.
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/TextureParameterMap.h"
#include "Graphics/MaterialStateOverride.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"
#include <string>
namespace ECBase { class ECString; }
namespace Math { class VectorUA4f; }
namespace Graphics {
class MaterialObject;
class MaterialSemantic;
class MaterialParameterBlock;
class MaterialPass;
class ParameterRequest;
class MaterialObjectInstance : public IMemoryFootprint {
public:
    // A parameter's value source. vftables 0x00AF26E0 (<float>), 0x00AF26F4 (<Math::VectorUA4f>), 0x00AF2708
    // (<ECBase::ECDynArray<Math::VectorUA4f>>), 0x00AF271C (<Math::Matrix4x4f>): the scalar deleting destructor, then
    // three pure virtuals.
    template<class T> class IParameterValueProvider {
    public:
        virtual ~IParameterValueProvider();
        virtual void* Get() = 0;
        virtual void Set(const T* value) = 0;
        // The executable has a third pure virtual method at vftable offset 0x0C (the by-value providers fill it with
        // Stub::ReturnFalse 0x005C5E80, the by-reference ones with Stub::ReturnTrue 0x004137C0).
        virtual void unk0C() = 0;
    };
    // How a provider holds its value: a pointer to the caller's (vftable 0x00AF276C: Get Stub::GetDword_0x4, Set
    // Stub::SetDword_0x4) or a copy (vftable 0x00AF2780: Get Stub::GetAddress_0x4, Set 0x004F2950).
    template<class T> struct ParameterAccessByReference {
        __forceinline ParameterAccessByReference(const void* v) : value((T*)v) {}
        T* value;
    };
    template<class T> struct ParameterAccessByValue {
        __forceinline ParameterAccessByValue(const void* v) { value = *(const T*)v; }  // assigned (Math::Matrix4x4f: four movaps, 0x004F2A50)
        T value;
    };
    // vftables 0x00AF2730..0x00AF27EC; the virtuals are out of line (the exe's folded stubs).
    template<class T, class A> class ParameterValueProvider : public IParameterValueProvider<T> {
    public:
        __forceinline ParameterValueProvider(const void* src) : access(src) {}
        virtual void* Get();
        virtual void Set(const T* value);
        virtual void unk0C();
        A access;  // +0x04
    };

    MaterialObjectInstance(const void* materialObject);                // 0x004F5080
    virtual ~MaterialObjectInstance();                                 // 0x004F5220
    virtual void GetMemoryFootprint(int* systemBytes, int* otherBytes);  // 0x004F2D80
    virtual bool Render(void* p1, void* p2, void* p3);                 // 0x004F5840
    virtual void VisitResources(void* sink);                           // 0x004F2C50
    bool SelectSemantic(void* name);
    void ApplyDeclaredTextures(const ECBase::ECString& infix);         // 0x004F6310
    void ApplyLightmapTexture(const wchar_t* name);                    // 0x004F64C0
    void SetSemanticOverride(void* material, int clearAfterRender);   // 0x004F2810
    void SetInstanceOverride(void* instance, int clearAfterRender);   // 0x004F2830
    bool IsValid() const;
    MaterialSemantic* GetSemantic() const;
    MaterialSemantic* FindSemantic(const ECBase::ECString& name);
    unsigned long long GetCategories();                                // 0x004F2510
    bool HasTextureParameters();                                       // 0x004F2990
    bool HasSemanticAffinity(int affinity);                            // 0x004F2B40
    static void* __stdcall CreateVector4Provider(void* value, bool byReference);       // 0x004F29B0
    void* CreateMatrixProvider(void* value, bool byReference);  // 0x004F2A50 (SetMatrixParameter 0x004F4131 passes this in ecx)
    static void* __stdcall CreateVector4ArrayProvider(void* value, bool byReference);  // 0x004F4670
    void* CreateVector4ArrayProvider(ECBase::ECDynArray<Math::VectorUA4f>* value, bool byReference);  // 0x004F4670 (SetVector4ArrayParameter 0x004F4801 passes this in ecx)
    bool ProvideParameter(ParameterRequest* request, void* passBlock);  // 0x004F3050
    void ApplyPassParameters(MaterialPass* pass, unsigned int index);  // 0x004F3340
    void PreparePassBlock(MaterialPass* pass, unsigned int index);     // 0x004F4250
    float* GetFloatParameter(void* name);                              // 0x004F2FD0
    float* GetVector4Parameter(void*);
    void* GetTextureParameter(void*);
    void RemoveVector4ArrayParameter(void* name);                      // 0x004F3E40
    void RemoveTextureParameter(void* name);                           // 0x004F4CC0
    void SetFloatParameter(void* name, float* value, bool byReference);  // 0x004F3FE0
    void SetMatrixParameter(void* name, const void* value, bool byReference);  // 0x004F40B0
    void SetParameter(void* name, void* value, int byRef);
    void SetParameter(const ECBase::ECString& name, const Math::VectorUA4f& value, bool byRef);  // 0x004F3F40
    void SetLightmapOffsetAndScale(void* value);                       // 0x004F4760
    void SetMaterialObject(void* objectHandle);                        // 0x004F49B0
    void ClearParameters();                                            // 0x004F4A60
    void* GetVector4ArrayParameter(void* name);                        // 0x004F41D0
    void SetVector4ArrayParameter(void* name, void* values, bool);
    bool RenderPasses(void* p1, void* p2, void* p3, MaterialPass* pass, unsigned int index);  // 0x004F4AC0 (pass: PreparePassBlock's and Apply's)
    // 0x004F5CE0 (ret 8 at 0x004F5D77): both strings by address; AnimBase::ResetGore 0x00A60E50, AnimBaseWield::LoadWeapon
    // 0x00A672F0 and AnimBase::SetHeraldryMap 0x00A60D50 pass ECStrings (a literal's ECString temporary for the name)
    void SetTextureParameter(const ECBase::ECString& name, const ECBase::ECString& resourceName);
    void* ResolveShader();  // 0x0046F6D0 (ecx only: follows inst44 to the last instance, then its technique)
    void SetTextureParameterFromHandle(void*, void*);                  // 0x004F5D80 (a SynchSafePointer*)
    void CopyParametersFrom(MaterialObjectInstance* source);  // 0x004F5E30 (Object::TakeOverFrom 0x0054E180)
    static int s_constructDestructCount;                               // 0x00C30314
    static ECBase::ECString s_lightmapTextureParamName;                // 0x00C30388
    static std::wstring s_fallbackMaterialObjectName;                  // 0x00C303C0

    Multithreading::SynchSafePointer<MaterialObject> materialObject;   // +0x04 (0x004F50BD SynchSafePointer(0))
    MaterialSemantic* semantic;                                        // +0x0C (0x004F50CF)
    bool flag10;                                                       // +0x10 (0x004F50D2 = 1)
    int unk14[6];                                                      // +0x14 (a 0x18-byte memset in the constructor)
    ECBase::ECDynArray<MaterialParameterBlock*> passBlocks;            // +0x2C (0x004F50D5; the destructor deletes each)
    // +0x3C: the semantic override and its clear-after-render flag (SetSemanticOverride 0x004F2810; the library's sem3c
    // is .first): a pair, default-constructed (the constructor zeroes both before the EH state of +0x4C, 0x004F50DD)
    std::pair<MaterialSemantic*, int> semanticOverride;
    MaterialObjectInstance* inst44;                                    // +0x44 (SetInstanceOverride 0x004F2830)
    int unk48;                                                         // +0x48 (its clear-after-render flag)
    TextureParameterMap textureParameters;                             // +0x4C (0x004F50FD)
    Map<unsigned int, void*> vector4ArrayProviders;                    // +0x64
    Map<unsigned int, void*> vector4Providers;                         // +0x78
    Map<unsigned int, void*> floatProviders;                           // +0x8C
    Map<unsigned int, void*> matrixProviders;                          // +0xA0
    MaterialStateOverride stateOverride;                               // +0xB4 (0x004F51B8)
};
typedef char MaterialObjectInstance_size[sizeof(MaterialObjectInstance) == 0xE0 ? 1 : -1];

}
typedef char MaterialObjectInstance_size[sizeof(Graphics::MaterialObjectInstance) == 0xE0 ? 1 : -1];
