#pragma once
namespace Graphics { struct DeviceStatePair; }
#include <stddef.h>
#include "Renderer/VertexStreamList.h"
#include "GraphicsStructures/VertexElement.h"
// GraphicsStructures::SpeedTreeModel: one SpeedTree model (all trees of one
// species), the exe's class with RTTI and a one-slot vftable: slot 0 0x00536E60
// `scalar deleting destructor' (RTTI -> COL -> vftable 0x00AF75EC). Size 0xD60:
// `push 0xD60` before operator new at 0x00536D95 (SpeedTreeLibrary::AddTree),
// constructor 0x005355B0 called at 0x00536DB2 (structs.csv
// SpeedTreeModel.sizeof). Every member below is a structs.csv row with its
// witness in the comment; bytes without a row stay pad_XXXX with their extent.
// The SDK class CSpeedTreeRT is the base (0x005355DC calls its constructor
// 0x0090A530 on this); its own data is not shown by the exe, so it is part of
// the pad below +0xF8 and CSpeedTreeRT carries no members. Vector members are
// the unaligned Math::VectorUA4f: a 16-aligned member would move the first
// member after the vptr to +0x10, which the exe does not do (constructor stores
// at +0xF8).
#include <xmmintrin.h>
#include <vector>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Map.h"
#include "FixedArray.h"
#include "CSpeedTreeRT.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Math/Float4.h"
namespace Graphics
{
class MaterialObjectInstance;
class MaterialSemantic;
class RenderStream;
} // namespace Graphics
namespace Renderer
{
class RenderContext;
}
class CSpeedWind;

namespace GraphicsStructures
{
class SpeedTreeInstance;
struct LeafLod;
class SpeedTreeLibrary;
class SpeedTreeModel : public CSpeedTreeRT
{
  public:
    // 0x1C0 bytes (structs.csv KindGeometry.sizeof: five of them at +0x1EC,
    // stride 0x1C0, constructor 0x00535440)
    class KindGeometry
    {
      public:
        KindGeometry(); // 0x00535440
        ~KindGeometry();
        VertexElement *vertexElements;       // +0x00 (0x00533D4B mov [edi],ebp)
        unsigned int vertexSize;             // +0x04
        unsigned int vertexCount;            // +0x08
        Map<int, int> elementKinds;          // +0x0C, 0x14 bytes (0x00533D26 lea ecx,[edi+0xC])
        FixedArray<unsigned int> indices;    // +0x20, 8 bytes (constructor 0x00455B30 at 0x0053549C)
        CSpeedTreeRT::SGeometry sdkGeometry; // +0x28, 0x198 bytes (0x0090A518 at 0x005354A9)
    };
    // the per-LOD mesh table: {data +0, count +4}
    class LodMeshArray
    {
      public:
        void *GetAt(unsigned int index);
        static void *s_default;
        void **data;        // +0x0 (0x0052D111 mov ecx,[ecx])
        unsigned int count; // +0x4 (0x0052D104 cmp eax,[ecx+4])
    };

    virtual ~SpeedTreeModel();                              // slot 0, 0x00536E60 (body 0x00535850)
    static int s_instanceCount;                             // count of live models: +1 in the constructor 0x005355B0
                                                            // (0x0053581F), -1 in the destructor 0x00535850
    SpeedTreeModel(int modelId, SpeedTreeLibrary *library); // 0x005355B0
    void FillBillboardInstance(void *, Math::VectorUA4f *);             // 0x00530A20
    // matched members, in address order (signatures from the matched definitions)
    bool IsEnabled() const;                                         // 0x0052CC50
    void SetEnabled(bool enabled);                                  // 0x0052C070
    void BuildLeafVertexElements(unsigned int kind);                // 0x0052C0A0
    unsigned int GetVertexStride(int kind);                         // 0x0052C400
    unsigned int GetVertexCount(int kind);                          // 0x0052C460
    void ReleaseGeometry(unsigned int kind);                        // 0x0052C4C0
    void FillLeafCardVertices(char *dest, const LeafLod *leaves);   // 0x0052C5B0
    void FillLeafMeshVertices(char *dest, const LeafLod *geometry); // 0x0052C8E0
    void UpdateAlphaMultiplier();                                   // 0x0052CC60
    bool CreateMaterials();                                         // 0x0052D870
    void ReleaseAllGeometry();                                      // 0x0052DD20
    bool SelectKind(int kind);                                      // 0x0052DD60
    void DrawLeafInstance(SpeedTreeInstance *instance,
                          Renderer::RenderContext *drawArg);      // 0x0052DE10
    void SetInstanceConstants(void *instance); // 0x0052DFA0
    void SetBranchMaterialMaps(CSpeedTreeRT::SMapBank *mapBank); // 0x0052F400
    void SetFrondMaterialMaps(CSpeedTreeRT::SMapBank *mapBank);  // 0x0052F6D0
    bool SetupMaterials();                     // 0x0052F9C0
    void CreateLeafCardLodMeshes(ECBase::ECDynArray<Renderer::VertexStreamEntry> *buffer,
                                 unsigned int baseOffset);                                            // 0x00530960
    void AppendBillboardTexCoords(SpeedTreeLibrary *library);                                         // 0x00530B70
    void DrawInstance(SpeedTreeInstance *instance, Renderer::RenderContext *drawArg);                                                 // 0x00530C20
    void UpdateShaderConstants();                                                                     // 0x00530DB0
    GraphicsStructures::SpeedTreeInstance *CreateInstance();                                                                           // 0x00532830
    void BuildGeometry(int kind);                                                                     // 0x005339E0
    void FillVertexBuffer(char *dest, int kind);                                                      // 0x005359F0
    void WriteVertices(char *dest, const SGeometry::IndexedGeometry *geometry, KindGeometry *layout); // 0x00533F70
    void CreateLeafMeshLodMeshes(ECBase::ECDynArray<Renderer::VertexStreamEntry> *buffer,
                                 unsigned int baseOffset); // 0x00535A80
    void BuildIndexBuffers(ECBase::ECDynArray<Renderer::VertexStreamEntry> *vertexBuffers, unsigned int baseVertex,
                           unsigned int kind);                                                     // 0x00536E80
    void EnsureSptExtension(ECBase::ECString *wstr);                                               // 0x0052BFA0
    void ScaleExtent(float *colors, float scale);                                                  // 0x0052C040
    bool LoadTree(const ECBase::ECString &name, CSpeedWind *speedWind, float width, float height); // 0x00531B80
    bool Compute(CSpeedTreeRT::ELightingMethod *lightingMethods,
                 CSpeedTreeRT::EWindMethod *windMethods); // 0x00533DA0

    char pad_0004[0xF4];                                   // +0x4: no witness for these bytes (CSpeedTreeRT
                                                           // subobject region before +0xF8)
    SpeedTreeLibrary *library;                             // +0xF8: 0x005355F7 mov [esi+0xF8],eax: the SpeedTreeLibrary
    int index;                                             // +0xFC: 0x00535601 mov [esi+0xFC],0xFFFFFFFF
    float branchMaterialColors[13];                        // +0x100: 0x00533E37 lea ebp,[ebx+0x100] and
                                                           // rep movsd 13 dwords from GetBranchMaterial
                                                           // (0x00533E32)
    float leafMaterialColors[13];                          // +0x134: 0x00533E51 lea edi,[ebx+0x134] and
                                                           // rep movsd 13 dwords from GetLeafMaterial
                                                           // (0x00533E4A)
    float frondMaterialColors[13];                         // +0x168: 0x00533E67 lea edi,[ebx+0x168] and
                                                           // rep movsd 13 dwords from GetFrondMaterial
                                                           // (0x00533E60)
    CSpeedTreeRT::SLightShaderParams lightShaderParams;    // +0x19C, 0x20 bytes: constructor 0x0090A52A at
                                                           // 0x00535607; members are the eight structs.csv rows
                                                           // lightScalarGlobal (+0x19C) .. billboardScalarZ
                                                           // (+0x1B8)
    unsigned int flags;                                    // +0x1BC: 0x0052C077 and dword [ecx+0x1BC],0xFBFFFFFF
    float unk1C0;                                          // +0x1C0: -1.0f stored by the constructor
                                                           // (SpeedTreeModel::SpeedTreeModel 0x005355B0)
    float unk1C4;                                          // +0x1C4: -1.0f stored by the constructor
    ECBase::ECString name;                                 // +0x1C8: 0x0053560C lea ecx,[esi+0x1C8]
    unsigned int modelId;                                  // +0x1E4: 0x00535711 mov [esi+0x1E4],ecx (first ctor
                                                           // argument, the counter [0x00C31694] from 0x00536DB2)
    int instanceCount;                                     // +0x1E8: 0x00532871 mov ecx,[esi+0x1E8]
    KindGeometry branchGeometry;                           // +0x1EC: 0x00535622 call 0x535440 on esi+0x1EC
    KindGeometry frondGeometry;                            // +0x3AC: 0x00535632 on esi+0x3AC
    KindGeometry leafCardGeometry;                         // +0x56C: 0x00535642 on esi+0x56C
    KindGeometry leafMeshGeometry;                         // +0x72C: 0x00535652 on esi+0x72C
    KindGeometry billboardGeometry;                        // +0x8EC: 0x00535662 on esi+0x8EC
    unsigned int kindMask;                                 // +0xAAC: 0x0052DD64 test [ecx+0xAAC],eax
    float leafRockScalar;                                  // +0xAB0: 0x00531384 fld [esi+0xAB0] becomes x of
                                                           // g_vLeafAngleScalars (+0xC6C)
    float leafRustleScalar;                                // +0xAB4: 0x00531374 fld [esi+0xAB4] becomes y of
                                                           // g_vLeafAngleScalars
    int field_0xAB8;                                       // +0xAB8: 0x00535AF2 mov edi, dword ptr [esi + 0xab8]
    int *field_0xABC;                                      // +0xABC: 0x0052C513 mov eax, dword ptr [esi + 0xabc]
    int *field_0xAC0;                                      // +0xAC0: 0x0052C530 mov eax, dword ptr [esi + 0xac0]
    int *lodCounts;                                        // +0xAC4: 0x005309A0 mov ecx, dword ptr [esi + 0xac4]
    float cameraAzimuth;                                   // +0xAC8: 0x00530F9A fst [esi+0xAC8]: atan2(-D.y, -D.x)
                                                           // of the SpeedTree camera direction D, plus 2*pi when
                                                           // negative (0x
    float alphaMultiplier;                                 // +0xACC: 0x0052FCA2 lea eax,[esi+0xACC] bound as
                                                           // g_fAlphaMultiplier
    float billboardNormals[16];                            // +0xAD0: 0x00531098..0x005310FA stores four
                                                           // Vector4 (w = 0) from the pointer at scratch
                                                           // S360Billboard+0x1C after Update (plain floats:
                                                           // the constructor does not run VectorUA4f())
    float billboardBinormals[16];                          // +0xB10: 0x00531126..0x0053118B from
                                                           // S360Billboard+0x20 (plain floats: the
                                                           // constructor does not run VectorUA4f())
    float billboardTangents[16];                           // +0xB50: 0x005311B0..0x00531210 from
                                                           // S360Billboard+0x24 (plain floats: the
                                                           // constructor does not run VectorUA4f())
    ECBase::ECDynArray<Math::VectorUA4f> irradianceParams; // +0xB90: 0x00535675 call 0x0046C3B0
                                                           // (std::vector<Vector4>::vector) with the size argument
                                                           // ebx = 0 (xor at 0x005355E5),
    KindGeometry *currentGeometry;                         // +0xBA0: 0x0052DDC6 mov [ecx+0xba0],edx
    int selectedKind;                                      // +0xBA4: 0x0052DD6A mov [ecx+0xBA4],eax
    float lightDirection[4];                               // +0xBA8: 0x00530DC1 lea ecx,[esi+0xBA8], copy of
                                                           // SpeedTree::LightDirection 0x00C31718 (plain
                                                           // floats: the constructor does not run VectorUA4f())
    float lightDiffuse[4];                                 // +0xBB8: 0x00530DD6 lea ecx,[esi+0xBB8], copy of
                                                           // SpeedTree::LightDiffuse 0x00C31728, then its w
                                                           // (+0xBC4) replaced at 0x (plain floats: the
                                                           // constructor does not run VectorUA4f())
    float treeScale;                                       // +0xBC8: 0x00535752 constructor store
    float treePos[4];                                      // +0xBCC: 0x0052FC63 lea eax,[esi+0xBCC] bound as g_vTreePos
                                                           // (plain floats: the constructor does not run VectorUA4f())
    float branchAmbient[4];                                // +0xBDC: 0x00530E75 lea ecx,[esi+0xBDC] (plain
                                                           // floats: the constructor does not run VectorUA4f())
    float frondAmbient[4];                                 // +0xBEC: 0x00530EA6 lea ecx,[esi+0xBEC] (plain
                                                           // floats: the constructor does not run VectorUA4f())
    float leafMeshAmbient[4];                              // +0xBFC: 0x0053124C lea ecx,[esi+0xBFC] (plain
                                                           // floats: the constructor does not run VectorUA4f())
    float leafCardAmbient[4];                              // +0xC0C: 0x005312B4 lea ecx,[esi+0xC0C] (plain
                                                           // floats: the constructor does not run VectorUA4f())
    float branchDiffuse[4];                                // +0xC1C: 0x0053051F lea eax,[esi+0xC1C] bound as
                                                           // g_vMaterialDiffuse of the branch material (plain
                                                           // floats: the constructor does not run VectorUA4f())
    float frondDiffuse[4];                                 // +0xC2C: 0x0053063F lea ecx,[esi+0xC2C] bound as
                                                           // g_vMaterialDiffuse of the frond material (plain
                                                           // floats: the constructor does not run VectorUA4f())
    float leafMeshDiffuse[4];                              // +0xC3C: 0x00531297 lea ecx,[esi+0xC3C] (plain
                                                           // floats: the constructor does not run VectorUA4f())
    float leafCardDiffuse[4];                              // +0xC4C: 0x005312E5 lea ecx,[esi+0xC4C] (plain
                                                           // floats: the constructor does not run VectorUA4f())
    Math::VectorUA4f colorMultiplier;                      // +0xC5C: 0x00535687 constructor lea
                                                           // ecx,[esi+0xC5C] (1,1,1,1) via 0x004D4DD0
    float leafAngleScalars[4];                             // +0xC6C: 0x00531316 lea ecx,[esi+0xC6C] (plain
                                                           // floats: the constructor does not run VectorUA4f())
    float branchDiffuseScale[4];                           // +0xC7C: 0x00530E0C lea ecx,[esi+0xC7C], copy
                                                           // of the Vector4 at 0x00BF7410 with rgb times w
                                                           // (x87 traced 0x00530DFE..0x0
    float frondDiffuseScale[4];                            // +0xC8C: 0x00530E36 lea ecx,[esi+0xC8C] copy
    float leafMeshDiffuseScale[4];                         // +0xC9C: 0x00530E46 lea edi,[esi+0xC9C] copy
    float leafCardDiffuseScale[4];                         // +0xCAC: 0x00530E58 lea ebx,[esi+0xCAC] copy
    float leafLightingAdjust;                              // +0xCBC: 0x0053123D fstp [esi+0xCBC] from
                                                           // CSpeedTreeRT::GetLeafLightingAdjustment (call
                                                           // 0x00531238)
    float m0cc0[4];                                        // +0xCC0: 0x0052E003 movaps xmmword ptr [edi + 0xcc0], xmm0
                                                           // (plain floats: the constructor does not run VectorUA4f())
    float m0cd0[4];                                        // +0xCD0: 0x0052E011 movaps xmmword ptr [edi + 0xcd0], xmm0
                                                           // (plain floats: the constructor does not run VectorUA4f())
    float m0ce0[4];                                        // +0xCE0: 0x0052E01F movaps xmmword ptr [edi + 0xce0], xmm0
                                                           // (plain floats: the constructor does not run VectorUA4f())
    float m0cf0[4];                                        // +0xCF0: 0x0052E034 movaps xmmword ptr [edi + 0xcf0], xmm0
                                                           // (plain floats: the constructor does not run VectorUA4f())
    float rotationTrigValues[4];                           // +0xD00: 0x0052FCCB lea of +0xD00 bound as
                                                           // g_vRotationTrigValues (plain floats: the
                                                           // constructor does not run VectorUA4f())
    float windMatrixOffset;                                // +0xD10: 0x0052FB61 lea edi,[esi+0xD10] bound as
                                                           // g_fWindMatrixOffset
    Graphics::MaterialSemantic *field_0xD14;                                     // +0xD14: 0x0052D931 mov dword ptr [esi + 0xd14], eax
    Graphics::MaterialSemantic *field_0xD18;                                     // +0xD18: 0x0052DB25 mov dword ptr [esi + 0xd18], eax
    Graphics::MaterialSemantic *field_0xD1C;                                     // +0xD1C: 0x0052DBEB mov dword ptr [esi + 0xd1c], eax
    Graphics::MaterialSemantic *field_0xD20;                                     // +0xD20: 0x0052D96A mov dword ptr [esi + 0xd20], eax
    Graphics::MaterialSemantic *field_0xD24;                                     // +0xD24: 0x0052DB5E mov dword ptr [esi + 0xd24], eax
    Graphics::MaterialObjectInstance *branchMaterial;      // +0xD28: 0x00534D6C mov edi,[esi+0xD28] (kind 1
    Graphics::MaterialObjectInstance *frondMaterial;       // +0xD2C: 0x0052DD9E mov eax,[ecx+0xd2c]
    Graphics::MaterialObjectInstance *leafCardMaterial;    // +0xD30: 0x0052DDAC mov eax,[ecx+0xd30]
    Graphics::MaterialObjectInstance *leafMeshMaterial;    // +0xD34: 0x0052DDBA mov eax,[ecx+0xd34]
    Graphics::MaterialObjectInstance *selectedMaterial;    // +0xD38: 0x0052DDCC mov [ecx+0xd38],eax
    ECBase::ECDynArray<Graphics::RenderStream *> indexBufferHandles; // +0xD3C: 0x0053569F lea ecx,[esi+0xD3C]
    Graphics::DeviceStatePair *field_0xD4C;        // +0xD4C: 0x0052DA34 mov dword ptr [esi + 0xd4c], eax
    Graphics::DeviceStatePair *field_0xD50; // +0xD50: 0x0052DAF5 mov dword ptr [esi + 0xd50], eax
    char pad_0D54[0x4];        // +0xD54: no row in structs.csv covers these bytes
    unsigned char d58;         // +0xD58: 0x005356FD mov byte ptr [esi + 0xd58], bl
    char pad_0D59[0x7];        // +0xD59: no row in structs.csv covers these bytes
};
typedef char SpeedTreeModel_size[sizeof(SpeedTreeModel) == 0xD60 ? 1 : -1];
} // namespace GraphicsStructures
typedef char GraphicsStructures_SpeedTreeModel_off_library[offsetof(GraphicsStructures::SpeedTreeModel, library) == 0xF8
                                                               ? 1
                                                               : -1];
typedef char
    GraphicsStructures_SpeedTreeModel_off_index[offsetof(GraphicsStructures::SpeedTreeModel, index) == 0xFC ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_branchMaterialColors
    [offsetof(GraphicsStructures::SpeedTreeModel, branchMaterialColors) == 0x100 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafMaterialColors
    [offsetof(GraphicsStructures::SpeedTreeModel, leafMaterialColors) == 0x134 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_frondMaterialColors
    [offsetof(GraphicsStructures::SpeedTreeModel, frondMaterialColors) == 0x168 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_lightShaderParams
    [offsetof(GraphicsStructures::SpeedTreeModel, lightShaderParams) == 0x19C ? 1 : -1];
typedef char
    GraphicsStructures_SpeedTreeModel_off_flags[offsetof(GraphicsStructures::SpeedTreeModel, flags) == 0x1BC ? 1 : -1];
typedef char
    GraphicsStructures_SpeedTreeModel_off_name[offsetof(GraphicsStructures::SpeedTreeModel, name) == 0x1C8 ? 1 : -1];
typedef char
    GraphicsStructures_SpeedTreeModel_off_modelId[offsetof(GraphicsStructures::SpeedTreeModel, modelId) == 0x1E4 ? 1
                                                                                                                 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_instanceCount
    [offsetof(GraphicsStructures::SpeedTreeModel, instanceCount) == 0x1E8 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_branchGeometry
    [offsetof(GraphicsStructures::SpeedTreeModel, branchGeometry) == 0x1EC ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_frondGeometry
    [offsetof(GraphicsStructures::SpeedTreeModel, frondGeometry) == 0x3AC ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafCardGeometry
    [offsetof(GraphicsStructures::SpeedTreeModel, leafCardGeometry) == 0x56C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafMeshGeometry
    [offsetof(GraphicsStructures::SpeedTreeModel, leafMeshGeometry) == 0x72C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_billboardGeometry
    [offsetof(GraphicsStructures::SpeedTreeModel, billboardGeometry) == 0x8EC ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_kindMask
    [offsetof(GraphicsStructures::SpeedTreeModel, kindMask) == 0xAAC ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafRockScalar
    [offsetof(GraphicsStructures::SpeedTreeModel, leafRockScalar) == 0xAB0 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafRustleScalar
    [offsetof(GraphicsStructures::SpeedTreeModel, leafRustleScalar) == 0xAB4 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_field_0xAB8
    [offsetof(GraphicsStructures::SpeedTreeModel, field_0xAB8) == 0xAB8 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_field_0xABC
    [offsetof(GraphicsStructures::SpeedTreeModel, field_0xABC) == 0xABC ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_field_0xAC0
    [offsetof(GraphicsStructures::SpeedTreeModel, field_0xAC0) == 0xAC0 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_lodCounts
    [offsetof(GraphicsStructures::SpeedTreeModel, lodCounts) == 0xAC4 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_cameraAzimuth
    [offsetof(GraphicsStructures::SpeedTreeModel, cameraAzimuth) == 0xAC8 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_alphaMultiplier
    [offsetof(GraphicsStructures::SpeedTreeModel, alphaMultiplier) == 0xACC ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_billboardNormals
    [offsetof(GraphicsStructures::SpeedTreeModel, billboardNormals) == 0xAD0 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_billboardBinormals
    [offsetof(GraphicsStructures::SpeedTreeModel, billboardBinormals) == 0xB10 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_billboardTangents
    [offsetof(GraphicsStructures::SpeedTreeModel, billboardTangents) == 0xB50 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_irradianceParams
    [offsetof(GraphicsStructures::SpeedTreeModel, irradianceParams) == 0xB90 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_currentGeometry
    [offsetof(GraphicsStructures::SpeedTreeModel, currentGeometry) == 0xBA0 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_selectedKind
    [offsetof(GraphicsStructures::SpeedTreeModel, selectedKind) == 0xBA4 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_lightDirection
    [offsetof(GraphicsStructures::SpeedTreeModel, lightDirection) == 0xBA8 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_lightDiffuse
    [offsetof(GraphicsStructures::SpeedTreeModel, lightDiffuse) == 0xBB8 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_treeScale
    [offsetof(GraphicsStructures::SpeedTreeModel, treeScale) == 0xBC8 ? 1 : -1];
typedef char
    GraphicsStructures_SpeedTreeModel_off_treePos[offsetof(GraphicsStructures::SpeedTreeModel, treePos) == 0xBCC ? 1
                                                                                                                 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_branchAmbient
    [offsetof(GraphicsStructures::SpeedTreeModel, branchAmbient) == 0xBDC ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_frondAmbient
    [offsetof(GraphicsStructures::SpeedTreeModel, frondAmbient) == 0xBEC ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafMeshAmbient
    [offsetof(GraphicsStructures::SpeedTreeModel, leafMeshAmbient) == 0xBFC ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafCardAmbient
    [offsetof(GraphicsStructures::SpeedTreeModel, leafCardAmbient) == 0xC0C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_branchDiffuse
    [offsetof(GraphicsStructures::SpeedTreeModel, branchDiffuse) == 0xC1C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_frondDiffuse
    [offsetof(GraphicsStructures::SpeedTreeModel, frondDiffuse) == 0xC2C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafMeshDiffuse
    [offsetof(GraphicsStructures::SpeedTreeModel, leafMeshDiffuse) == 0xC3C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafCardDiffuse
    [offsetof(GraphicsStructures::SpeedTreeModel, leafCardDiffuse) == 0xC4C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_colorMultiplier
    [offsetof(GraphicsStructures::SpeedTreeModel, colorMultiplier) == 0xC5C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafAngleScalars
    [offsetof(GraphicsStructures::SpeedTreeModel, leafAngleScalars) == 0xC6C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_branchDiffuseScale
    [offsetof(GraphicsStructures::SpeedTreeModel, branchDiffuseScale) == 0xC7C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_frondDiffuseScale
    [offsetof(GraphicsStructures::SpeedTreeModel, frondDiffuseScale) == 0xC8C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafMeshDiffuseScale
    [offsetof(GraphicsStructures::SpeedTreeModel, leafMeshDiffuseScale) == 0xC9C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafCardDiffuseScale
    [offsetof(GraphicsStructures::SpeedTreeModel, leafCardDiffuseScale) == 0xCAC ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafLightingAdjust
    [offsetof(GraphicsStructures::SpeedTreeModel, leafLightingAdjust) == 0xCBC ? 1 : -1];
typedef char
    GraphicsStructures_SpeedTreeModel_off_m0cc0[offsetof(GraphicsStructures::SpeedTreeModel, m0cc0) == 0xCC0 ? 1 : -1];
typedef char
    GraphicsStructures_SpeedTreeModel_off_m0cd0[offsetof(GraphicsStructures::SpeedTreeModel, m0cd0) == 0xCD0 ? 1 : -1];
typedef char
    GraphicsStructures_SpeedTreeModel_off_m0ce0[offsetof(GraphicsStructures::SpeedTreeModel, m0ce0) == 0xCE0 ? 1 : -1];
typedef char
    GraphicsStructures_SpeedTreeModel_off_m0cf0[offsetof(GraphicsStructures::SpeedTreeModel, m0cf0) == 0xCF0 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_rotationTrigValues
    [offsetof(GraphicsStructures::SpeedTreeModel, rotationTrigValues) == 0xD00 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_windMatrixOffset
    [offsetof(GraphicsStructures::SpeedTreeModel, windMatrixOffset) == 0xD10 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_field_0xD14
    [offsetof(GraphicsStructures::SpeedTreeModel, field_0xD14) == 0xD14 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_field_0xD18
    [offsetof(GraphicsStructures::SpeedTreeModel, field_0xD18) == 0xD18 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_field_0xD1C
    [offsetof(GraphicsStructures::SpeedTreeModel, field_0xD1C) == 0xD1C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_field_0xD20
    [offsetof(GraphicsStructures::SpeedTreeModel, field_0xD20) == 0xD20 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_field_0xD24
    [offsetof(GraphicsStructures::SpeedTreeModel, field_0xD24) == 0xD24 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_branchMaterial
    [offsetof(GraphicsStructures::SpeedTreeModel, branchMaterial) == 0xD28 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_frondMaterial
    [offsetof(GraphicsStructures::SpeedTreeModel, frondMaterial) == 0xD2C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafCardMaterial
    [offsetof(GraphicsStructures::SpeedTreeModel, leafCardMaterial) == 0xD30 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_leafMeshMaterial
    [offsetof(GraphicsStructures::SpeedTreeModel, leafMeshMaterial) == 0xD34 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_selectedMaterial
    [offsetof(GraphicsStructures::SpeedTreeModel, selectedMaterial) == 0xD38 ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_indexBufferHandles
    [offsetof(GraphicsStructures::SpeedTreeModel, indexBufferHandles) == 0xD3C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_field_0xD4C
    [offsetof(GraphicsStructures::SpeedTreeModel, field_0xD4C) == 0xD4C ? 1 : -1];
typedef char GraphicsStructures_SpeedTreeModel_off_field_0xD50
    [offsetof(GraphicsStructures::SpeedTreeModel, field_0xD50) == 0xD50 ? 1 : -1];
typedef char
    GraphicsStructures_SpeedTreeModel_off_d58[offsetof(GraphicsStructures::SpeedTreeModel, d58) == 0xD58 ? 1 : -1];
