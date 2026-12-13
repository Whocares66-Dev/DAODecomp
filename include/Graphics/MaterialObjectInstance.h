#pragma once
// Graphics::MaterialObjectInstance, from the exe: 0xE0 bytes (0x004F7A45 push
// 0xE0 before the constructor 0x004F5080), vftable 0x00AF2800 (slots: scalar
// deleting destructor 0x004F5700, GetMemoryFootprint 0x004F2D80, Render
// 0x004F5840, VisitResources 0x004F2C50). Fields: the address library's
// structs.csv and the constructor 0x004F5080.
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/MaterialStateOverride.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"
#include <utility>

namespace ECBase
{
class ECString;
}
namespace Math
{
class VectorUA4f;
class Matrix4x4f;
} // namespace Math
namespace Renderer
{
class RenderContext;
}
namespace Graphics
{
class MaterialObject;
class MaterialTechnique;
class MemoryFootprintTally;
class Material;
class Batch;
class Texture;
class MaterialSemantic;
class MaterialParameterBlock;
class MaterialPass;
class MaterialParam;
// ResolveParameters creates requests with the MaterialParam factories.
typedef MaterialParam ParameterRequest;
class MaterialObjectInstance : public IMemoryFootprint
{
  public:
    // A parameter's value source. vftables 0x00AF26E0 (<float>), 0x00AF26F4
    // (<Math::VectorUA4f>), 0x00AF2708
    // (<ECBase::ECDynArray<Math::VectorUA4f>>), 0x00AF271C (<Math::Matrix4x4f>):
    // the scalar deleting destructor, then three pure virtuals.
    template <class T> class IParameterValueProvider
    {
      public:
        virtual ~IParameterValueProvider()
        {
        }
        virtual T *Get() = 0;
        virtual void Set(const T *value) = 0;
        // The executable has a third pure virtual method at vftable offset 0x0C
        // (the by-value providers fill it with folded return false 0x005C5E80, the
        // by-reference ones with folded return true 0x004137C0).
        virtual bool IsReference() = 0;
    };
    typedef IParameterValueProvider<Math::VectorUA4f> Vector4Provider;
    typedef IParameterValueProvider<ECBase::ECDynArray<Math::VectorUA4f> > Vector4ArrayProvider;
    typedef IParameterValueProvider<float> FloatProvider;
    typedef IParameterValueProvider<Math::Matrix4x4f> MatrixProvider;
    // How a provider holds its value: a pointer to the caller's (vftable
    // 0x00AF276C: Get folded get dword 0x4, Set folded set dword 0x4) or a copy
    // (vftable 0x00AF2780: Get folded get address 0x4, Set 0x004F2950).
    template <class T> class ParameterAccessByReference
    {
      public:
        ParameterAccessByReference(const T *v) : value(v)
        {
        }
        T *Get()
        {
            // The provider API exposes a mutable pointer even for a borrowed parameter.
            return const_cast<T *>(value);
        }
        void Set(const T *v)
        {
            value = v;
        }
        static bool IsReference()
        {
            return true;
        }
        const T *value;
    };
    template <class T> class ParameterAccessByValue
    {
      public:
        // Matrix values are assigned with four aligned SIMD copies in
        // CreateMatrixProvider.
        ParameterAccessByValue(const T *v)
        {
            value = *v;
        }
        T *Get()
        {
            return &value;
        }
        static bool IsReference()
        {
            return false;
        }
        T value;
    };
    // vftables 0x00AF2730..0x00AF27EC; the virtuals are out of line (the exe's
    // folded stubs).
    template <class T, class A> class ParameterValueProvider : public IParameterValueProvider<T>
    {
      public:
        ParameterValueProvider(const T *src) : access(src)
        {
        }
        virtual T *Get();
        virtual void Set(const T *value);
        virtual bool IsReference();
        A access; // +0x04
    };

    MaterialObjectInstance(Multithreading::SynchSafePointer<MaterialObject> *materialObject); // 0x004F5080
    virtual ~MaterialObjectInstance();                                                        // 0x004F5220
    virtual void GetMemoryFootprint(int *systemBytes,
                                    int *otherBytes);                                       // 0x004F2D80
    virtual bool Render(Batch *batch, Renderer::RenderContext *context, int instanceCount); // 0x004F5840
    virtual void VisitResources(Graphics::MemoryFootprintTally *sink);                      // 0x004F2C50
    const ECBase::ECString &GetName();                                                      // 0x004F2710
    Multithreading::SynchSafePointer<Material> *GetShaderPointer();                         // 0x004F2720
    int GetMaterialSerial();                                                                // 0x004F2730
    ECBase::ECDynArray<MaterialSemantic *> *GetSemantics();                                 // 0x004F2790
    bool SelectSemantic(const ECBase::ECString *name);                                      // 0x004F2750
    void ApplyDeclaredTextures(const ECBase::ECString &infix);                              // 0x004F6310
    void ApplyLightmapTexture(const wchar_t *name);                                         // 0x004F64C0
    void SetSemanticOverride(MaterialSemantic *material, int clearAfterRender);             // 0x004F2810
    void SetInstanceOverride(MaterialObjectInstance *instance, int clearAfterRender);       // 0x004F2830
    bool IsValid() const;                                                                   // 0x004F2800
    MaterialSemantic *GetSemantic() const;      // 0x0053CC40 (folded getter of +0xC)
    MaterialSemantic *FindMaterialById(int id); // 0x004F27D0 (its material's semantic by id: FindSemanticById)
    Multithreading::SynchSafePointer<MaterialObject> *GetMaterialObjectHandle(); // 0x006EF100
    MaterialSemantic *FindSemantic(const ECBase::ECString &name);
    unsigned long long GetCategories();                               // 0x004F2510
    void GetShaderControlData(void **outData, unsigned int *outSize); // 0x004F2530
    void SetBoolean(unsigned int index, bool asFloat, bool value);    // 0x004F2550
    bool HasTextureParameters();                                      // 0x004F2990
    bool HasSemanticAffinity(int affinity);                           // 0x004F2B40
    Vector4Provider *CreateVector4Provider(const Math::VectorUA4f *value,
                                           bool byReference); // 0x004F29B0
    MatrixProvider *CreateMatrixProvider(const Math::Matrix4x4f *value,
                                         bool byReference); // 0x004F2A50 (SetMatrixParameter
                                                            // 0x004F4131 passes this in ecx)
    Vector4ArrayProvider *CreateVector4ArrayProvider(ECBase::ECDynArray<Math::VectorUA4f> *value,
                                                     bool byReference); // 0x004F4670 (SetVector4ArrayParameter
                                                                        // 0x004F4801 passes this in ecx)
    bool ProvideParameter(ParameterRequest *request,
                          MaterialParameterBlock *passBlock); // 0x004F3050
    void ApplyPassParameters(MaterialPass *pass,
                             unsigned int index);                                                 // 0x004F3340
    void PreparePassBlock(MaterialPass *pass, unsigned int index);                                // 0x004F4250
    float *GetFloatParameter(const ECBase::ECString *name);                                       // 0x004F2FD0
    Math::VectorUA4f *GetVector4Parameter(const ECBase::ECString *name);                          // 0x004F4150
    Multithreading::SynchSafePointer<Texture> *GetTextureParameter(const ECBase::ECString *name); // 0x004F5DC0
    void RemoveFloatParameter(const ECBase::ECString *name);                                      // 0x004F3D40
    void RemoveVector4Parameter(const ECBase::ECString *name);                                    // 0x004F3DC0
    void RemoveMatrixParameter(const ECBase::ECString *name);                                     // 0x004F3EC0
    void RemoveVector4ArrayParameter(const ECBase::ECString *name);                               // 0x004F3E40
    void RemoveTextureParameter(const ECBase::ECString *name);                                    // 0x004F4CC0
    void SetFloatParameter(const ECBase::ECString *name, float *value,
                           bool byReference); // 0x004F3FE0
    void SetMatrixParameter(const ECBase::ECString *name, const float *value,
                            bool byReference); // 0x004F40B0
    void SetParameter(const ECBase::ECString &name, const Math::VectorUA4f &value,
                      bool byRef);                                                          // 0x004F3F40
    void SetLightmapOffsetAndScale(const Math::VectorUA4f *value);                          // 0x004F4760
    void SetMaterialObject(Multithreading::SynchSafePointer<MaterialObject> *objectHandle); // 0x004F49B0
    Multithreading::SynchSafePointer<MaterialObject> *GetMaterialObject(); // 0x006EF100 (folded Stub::GetAddress_0x4)
    void ClearParameters();                                                // 0x004F4A60
    ECBase::ECDynArray<Math::VectorUA4f> *GetVector4ArrayParameter(const ECBase::ECString *name); // 0x004F41D0
    void SetVector4ArrayParameter(const ECBase::ECString *name, ECBase::ECDynArray<Math::VectorUA4f> *values,
                                  bool byReference); // 0x004F4780
    bool RenderPasses(Batch *batch, Renderer::RenderContext *context, int instanceCount, MaterialPass *pass,
                      unsigned int index); // 0x004F4AC0 (pass: PreparePassBlock's and Apply's)
    void SetTextureParameter(const ECBase::ECString &name,
                             const ECBase::ECString &resourceName); // 0x004F5CE0
    Graphics::MaterialTechnique *ResolveShader();                   // 0x0046F6D0 (ecx only: follows inst44 to the last
                                                                    // instance, then its technique)
    void SetTextureParameterFromHandle(const ECBase::ECString *,
                                       Multithreading::SynchSafePointer<Texture> *); // 0x004F5D80 (a SynchSafePointer*)
    void CopyParametersFrom(MaterialObjectInstance *source); // 0x004F5E30 (Object::TakeOverFrom 0x0054E180)
    static int s_constructDestructCount;                     // 0x00C30314
    static ECBase::ECString s_lightmapTextureParamName;      // 0x00C30388
    static ECBase::ECString s_fallbackMaterialObjectName;    // 0x00C303C0

    Multithreading::SynchSafePointer<MaterialObject> materialObject; // +0x04 (0x004F50BD SynchSafePointer(0))
    MaterialSemantic *semantic;                                      // +0x0C (0x004F50CF)
    bool flag10;                                                     // +0x10 (0x004F50D2 = 1)
    float shaderControlBooleans[6];                          // +0x14, six 4-byte shader constants supplied as raw bytes
    ECBase::ECDynArray<MaterialParameterBlock *> passBlocks; // +0x2C (0x004F50D5; the destructor deletes each)
    // +0x3C: the semantic override and its clear-after-render flag
    // (SetSemanticOverride 0x004F2810; the library's sem3c is .first): a pair,
    // default-constructed (the constructor zeroes both before the EH state of
    // +0x4C, 0x004F50DD)
    std::pair<MaterialSemantic *, int> semanticOverride;
    MaterialObjectInstance *inst44; // +0x44 (SetInstanceOverride 0x004F2830)
    int unk48;                      // +0x48 (its clear-after-render flag)
    Map<unsigned int, Multithreading::SynchSafePointer<Texture> > textureParameters; // +0x4C (0x004F50FD)
    Map<unsigned int, Vector4ArrayProvider *> vector4ArrayProviders;                 // +0x64
    Map<unsigned int, Vector4Provider *> vector4Providers;                           // +0x78
    Map<unsigned int, FloatProvider *> floatProviders;                               // +0x8C
    Map<unsigned int, MatrixProvider *> matrixProviders;                             // +0xA0
    MaterialStateOverride stateOverride;                                             // +0xB4 (0x004F51B8)
};

} // namespace Graphics

// A float material parameter set by name (the gore thresholds).
__forceinline void SetGoreThreshold(Graphics::MaterialObjectInstance *instance, const ECBase::ECString &name,
                                    float *value)
{
    instance->SetFloatParameter(&name, value, false);
}
