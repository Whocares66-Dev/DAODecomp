#pragma once

// Graphics::MaterialObject, from the exe (dev/2026-11-24-cluster-SP.md, SP5):
// 0x158 bytes, RTTI: the SynchSafePointerList base (virtual, its base at
// +0x120, vftable 0x00AF41C4) and IMemoryFootprint (vftable 0x00AF41D0). Fields
// and the instruction behind each are in the address library's structs.csv
// (handle +8 ... declaredTextures +0x10C).
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/MaterialTextureDeclaration.h"
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/SynchSafePointerList.h"
#include "Math/VectorUA4f.h"
#include "Math/Matrix4x4f.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"

namespace Graphics
{
class GraphicsDriver;
class MemoryFootprintTally;
class Texture;
} // namespace Graphics

// Out of line in the exe (0x004F4D90, ret 4: the default taken by value).
template <>
Map<unsigned int, Multithreading::SynchSafePointer<Graphics::Texture> >::Map(
    Multithreading::SynchSafePointer<Graphics::Texture>);

// Out of line in the exe, the default taken by value (ret 0x10): 0x00501F00
// builds the array default with ECDynArray(0) and operator=, 0x005010F0
// copy-constructs the 16-byte default (0x00933D70).
template <> Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> >::Map(ECBase::ECDynArray<Math::VectorUA4f>);
template <> Map<unsigned int, Math::VectorUA4f>::Map(Math::VectorUA4f);
template <>
Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > &Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> >::
operator=(const Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > &);

namespace Graphics
{
class Material;
class MaterialArtParameter;
class MaterialSemantic;
class MaterialParam;
class MaterialParameterBlock;
// ResolveParameters creates requests with the MaterialParam factories.
typedef MaterialParam ParameterRequest;

class MaterialObject : public Multithreading::SynchSafePointerList<MaterialObject>, public IMemoryFootprint
{
  public:
    MaterialObject(Graphics::GraphicsDriver *resourceContext);               // 0x00502220
    virtual ~MaterialObject();                                               // 0x00502430
    virtual void GetMemoryFootprint(int *, int *);                           // 0x004FF470
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *); // 0x004FEFD0
    Multithreading::SynchSafePointer<Material> *GetMaterialHandle();         // 0x004F9390
    void Load();                                                             // 0x00502CD0
    void ClearParameters();                                                  // 0x00501A50
    Graphics::GraphicsDriver *GetResourceContext();                          // 0x004FE900
    void SetName(const ECBase::ECString &name); // 0x0057F630 (folded string assign into +0x1C)
    const ECBase::ECString &GetName();          // 0x004FE8F0
    ECBase::ECDynArray<MaterialTextureDeclaration> *GetDeclaredTextures(); // 0x004FE910
    void AddTextureRequest(const ECBase::ECString &name,
                           const ECBase::ECString &resource_name); // 0x00500DF0
    void SetOverride(const ECBase::ECString &name);                // 0x004FE930
    void SetMaterial(const ECBase::ECString &name);                // 0x00501540
    void SetSemantic(MaterialSemantic *semantic);                  // 0x004FE940
    MaterialSemantic *GetSemantic();                               // 0x0042F940 (the folded getter of +0x74;
                                     // MaterialObjectInstance::SetMaterialObject 0x004F4A41)
    bool IsValid();                                          // 0x004FE920 (the folded get byte 0x10: field10; the
                                                             // library's comment names it)
    float *FindFloatParameter(const ECBase::ECString *name); // 0x004FF250
    Math::VectorUA4f *FindVector4Parameter(const ECBase::ECString *name);                          // 0x004FF2C0
    bool HasVector4Parameter(const ECBase::ECString *name);                                        // 0x004FF370
    bool HasVector4ArrayParameter(const ECBase::ECString *name);                                   // 0x004FF3B0
    bool HasFloatParameter(const ECBase::ECString *name);                                          // 0x004FF3F0
    bool HasMatrixParameter(const ECBase::ECString *name);                                         // 0x004FF430
    ECBase::ECDynArray<Math::VectorUA4f> *FindVector4ArrayParameter(const ECBase::ECString *name); // 0x004FF730
    void SetFloatParameter(const ECBase::ECString *name, float value);                             // 0x00500FD0
    void SetSoundTypeParameter(const ECBase::ECString *name, unsigned int value);                  // 0x00501010
    void SetMatrixParameter(const ECBase::ECString *name, const float *matrix);                    // 0x00501050
    void SetVector4Parameter(const ECBase::ECString *name,
                             const Math::VectorUA4f &vector);                                           // 0x005015D0
    bool HasTextureParameter(const ECBase::ECString *name);                                             // 0x004FF330
    const Multithreading::SynchSafePointer<Texture> &GetTextureParameter(const ECBase::ECString *name); // 0x004FF220
    void SetTextureParameter(const ECBase::ECString *name,
                             const Multithreading::SynchSafePointer<Texture> &texture);                 // 0x00502800
    void SetTextureParameterByName(const ECBase::ECString *name, const ECBase::ECString *resourceName); // 0x00502840
    bool ApplyParamDefaults(ECBase::ECDynArray<MaterialArtParameter *> &params);                        // 0x005028C0
    bool ApplyMaterialDefaults();                                                                       // 0x00502BB0
    void SetVector4ArrayParameter(const ECBase::ECString *name,
                                  ECBase::ECDynArray<Math::VectorUA4f> *array); // 0x00502770
    void ProvideParameter(ParameterRequest *request,
                          MaterialParameterBlock *passBlock); // 0x004FF7A0
                                                              // (MaterialObjectInstance::ApplyPassParameters
                                                              // 0x004F33AF)
    static unsigned int s_nextId;                             // 0x00C310BC
    static int s_instanceCount;                               // 0x00C310C0

    Multithreading::SynchSafePointer<Material> handle;                             // +0x08
    bool field10;                                                                  // +0x10 (set to 1)
    unsigned int field14;                                                          // +0x14
    int field18;                                                                   // +0x18 (-1)
    ECBase::ECString name1C, name38, name54;                                       // +0x1C, +0x38, +0x54
    Graphics::GraphicsDriver *materialId;                                          // +0x70
    MaterialSemantic *semantic;                                                    // +0x74
    Map<unsigned int, Multithreading::SynchSafePointer<Texture> > textureDefaults; // +0x78
    Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > vector4ArrayDefaults; // +0x90
    Map<unsigned int, Math::VectorUA4f> vector4Defaults;                           // +0xB0
    Map<unsigned int, float> floatDefaults;                                        // +0xD0
    Map<unsigned int, unsigned int> soundTypeDefaults;                             // +0xE4
    Map<unsigned int, Math::Matrix4x4f *> matrixDefaults;                          // +0xF8
    ECBase::ECDynArray<MaterialTextureDeclaration> declaredTextures;               // +0x10C
    unsigned int serial;                                                           // +0x11C
};
} // namespace Graphics
