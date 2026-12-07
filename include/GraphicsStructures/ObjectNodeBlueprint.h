#pragma once
namespace Graphics { class GraphicsDriver; }
namespace Graphics
{
class MemoryFootprintTally;
class GraphicsDriver;
}
namespace Graphics { class GraphicsDriver; }
#include "Graphics/IMemoryFootprint.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/ModelExport.h"
#include <string>
#include <xmmintrin.h>
#include <stddef.h>
namespace ECBase
{
class ECString;
}
namespace Math
{
class VectorUA4f;
}
class Vector3;
namespace Physics
{
class RigidBodyPrototype;
}
namespace Graphics
{
class Batch;
}
namespace Graphics
{
class GraphicsDriver;
}
namespace GraphicsStructures
{
class Object;
class ObjectBlueprint;
class ObjectNode;
class ObjectNodeClothBlueprint;
class ObjectNodeMeshBlueprint;
class MeshChunk;
class __declspec(align(16)) ObjectNodeBlueprint : public Graphics::IMemoryFootprint
{
  public:
    virtual ObjectNode *Instantiate(char **, void *, Object *, Object *, ObjectBlueprint *, Graphics::GraphicsDriver *) = 0;
    virtual unsigned GetNodeSize() = 0; // new: slot 3 (+0xC) of the table for
                                        // Graphics::IMemoryFootprint at 0x008E17D6; pure virtual;
                                        // named after its override
                                        // GraphicsStructures::ObjectNodeAmbientLightBlueprint::GetNodeSize
                                        // at 0x0055F440;
    virtual int GetTreeSize(int arg);   // new: slot 4 (+0x10) of the table for
                                        // Graphics::IMemoryFootprint at 0x00571570;
    virtual int GetFilteredTreeSize();  // new: slot 5 (+0x14) of the table for
                                        // Graphics::IMemoryFootprint at 0x005715F0;
    virtual void AttachToObject(void *a1,
                                GraphicsStructures::ObjectNode *a2); // new: slot 6 (+0x18); the library names its overrides
                                           // GraphicsStructures::ObjectNodeEmitterBlueprint::AttachToObject
                                           // 0x00560370 and ObjectNodeEmitterGroupBlueprint::AttachToObject
                                           // 0x005B3400 (this header called it ResolveTargetNode, so the
                                           // overrides appended a slot);
    virtual void ApplyMorph(void *morphHandle, const void *weights,
                            char apply); // new: slot 7 (+0x1C) of the table for
                                         // Graphics::IMemoryFootprint at 0x00572290;
    virtual bool vf20();                 // new: slot 8 (+0x20) of the table for Graphics::IMemoryFootprint at
                                         // 0x005C5E80; no name known (folded return false);
    // The mesh override retains this signature. Callers supply a vector of
    // ECStrings.
    virtual void CollectMaterialNames(std::vector<std::wstring> *names); // new: slot 9 (+0x24) of the table for
                                                                         // Graphics::IMemoryFootprint at 0x00571AC0;
    virtual unsigned char GetUseVariationTint();                         // new: slot 10 (+0x28) of the table for
                                                 // Graphics::IMemoryFootprint at 0x005C5E80; named
                                                 // after its override
                                                 // GraphicsStructures::ObjectNodeMeshBlueprint::GetUseVariationTint
                                                 // at 0x0057CF00;
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *collector); // new: slot 11 (+0x2C) of the table for
                                                            // Graphics::IMemoryFootprint at 0x00571520;
    virtual bool IsMesh();       // new: slot 12 (+0x30) of the table for Graphics::IMemoryFootprint at
                                 // 0x005C5E80; true only in ObjectNodeMeshBlueprint's table (folded return true);
    virtual bool IsBone();       // new: slot 13 (+0x34) of the table for Graphics::IMemoryFootprint at
                                 // 0x005C5E80; true only in ObjectNodeBoneBlueprint's table (folded return true);
    virtual bool IsPointLight(); // new: slot 14 (+0x38) of the table for Graphics::IMemoryFootprint at
                                 // 0x005C5E80; true only in ObjectNodePointLightBlueprint's table (folded return true);
    virtual bool IsAmbientLight(); // new: slot 15 (+0x3C) of the table for Graphics::IMemoryFootprint at
                                   // 0x005C5E80; true only in ObjectNodeAmbientLightBlueprint's table
                                   // (folded return true);
    virtual bool IsLightProbe();   // new: slot 16 (+0x40) of the table for Graphics::IMemoryFootprint at
                                 // 0x005C5E80; true only in ObjectNodeLightProbeBlueprint's table (folded return true);
    virtual bool IsEmitter();     // new: slot 17 (+0x44) of the table for Graphics::IMemoryFootprint at
                                  // 0x005C5E80; true only in ObjectNodeEmitterBlueprint's table (folded return true);
    virtual bool IsTerrain();     // new: slot 18 (+0x48) of the table for Graphics::IMemoryFootprint at
                                  // 0x005C5E80; true only in ObjectNodeTerrainBlueprint's table (folded return true);
    virtual bool IsCloth();       // new: slot 19 (+0x4C) of the table for Graphics::IMemoryFootprint at
                                  // 0x005C5E80; true only in ObjectNodeClothBlueprint's table (folded return true);
    virtual bool IsCrust();       // new: slot 20 (+0x50) of the table for Graphics::IMemoryFootprint at
                                  // 0x005C5E80; true only in ObjectNodeCrustBlueprint's table (folded return true);
    virtual bool IsUsePoint();    // new: slot 21 (+0x54) of the table for Graphics::IMemoryFootprint at
                                  // 0x005C5E80; true only in ObjectNodeUsePointBlueprint's table (folded return true);
    virtual bool IsSnaptoPoint(); // new: slot 22 (+0x58) of the table for Graphics::IMemoryFootprint at
                                  // 0x005C5E80; true only in ObjectNodeSnaptoPointBlueprint's table (folded return
                                  // true);
    virtual bool IsEmitterTarget(); // new: slot 23 (+0x5C) of the table for Graphics::IMemoryFootprint at
                                    // 0x005C5E80; true only in ObjectNodeEmitterTargetBlueprint's table
                                    // (folded return true);
    virtual bool IsWeapontrail();   // new: slot 24 (+0x60) of the table for Graphics::IMemoryFootprint at
                                    // 0x005C5E80; true only in ObjectNodeWeapontrailBlueprint's table (folded return
                                    // true);
    virtual bool IsEmitterGroup();  // new: slot 25 (+0x64) of the table for Graphics::IMemoryFootprint at
                                    // 0x005C5E80; true only in ObjectNodeEmitterGroupBlueprint's table
                                    // (folded return true);
    // Slot 26 returns null on the base and this on mesh nodes. ApplyMorph (0x0057DD72)
    // uses the returned pointer to read the mesh blueprint's material name and bounding shape.
    virtual ObjectNodeMeshBlueprint *vf68();
    virtual ObjectNodeBlueprint *GetMeshBlueprint(); // new: slot 27 (+0x6C) of the table for Graphics::IMemoryFootprint
                                                     // at 0x004137B0; ObjectNodeMeshBlueprint's table returns this
                                                     // (folded return this);
    virtual ObjectNodeBlueprint *GetBoneBlueprint(); // new: slot 28 (+0x70) of the table for Graphics::IMemoryFootprint
                                                     // at 0x004137B0; ObjectNodeBoneBlueprint's table returns this
                                                     // (folded return this);
    virtual ObjectNodeBlueprint *GetPointLightBlueprint();    // new: slot 29 (+0x74) of the table for
                                                              // Graphics::IMemoryFootprint at 0x004137B0;
                                                              // ObjectNodePointLightBlueprint's table returns this
                                                              // (folded return this);
    virtual ObjectNodeBlueprint *GetAmbientLightBlueprint();  // new: slot 30 (+0x78) of the table for
                                                              // Graphics::IMemoryFootprint at 0x004137B0;
                                                              // ObjectNodeAmbientLightBlueprint's table returns this
                                                              // (folded return this);
    virtual ObjectNodeBlueprint *GetLightProbeBlueprint();    // new: slot 31 (+0x7C) of the table for
                                                              // Graphics::IMemoryFootprint at 0x004137B0;
                                                              // ObjectNodeLightProbeBlueprint's table returns this
                                                              // (folded return this);
    virtual ObjectNodeBlueprint *GetEmitterBlueprint();       // new: slot 32 (+0x80) of the table for
                                                              // Graphics::IMemoryFootprint at 0x004137B0;
                                                              // ObjectNodeEmitterBlueprint's table returns this
                                                              // (folded return this);
    virtual ObjectNodeBlueprint *GetTerrainBlueprint();       // new: slot 33 (+0x84) of the table for
                                                              // Graphics::IMemoryFootprint at 0x004137B0;
                                                              // ObjectNodeTerrainBlueprint's table returns this
                                                              // (folded return this);
    virtual ObjectNodeClothBlueprint *GetClothBlueprint();    // new: slot 34 (+0x88) of the table for
                                                              // Graphics::IMemoryFootprint at 0x004137B0; no name
                                                              // known (folded return zero);
    virtual ObjectNodeBlueprint *GetCrustBlueprint();         // new: slot 35 (+0x8C) of the table for
                                                              // Graphics::IMemoryFootprint at 0x004137B0;
                                                              // ObjectNodeCrustBlueprint's table returns this
                                                              // (folded return this);
    virtual ObjectNodeBlueprint *GetUsePointBlueprint();      // new: slot 36 (+0x90) of the table for
                                                              // Graphics::IMemoryFootprint at 0x004137B0;
                                                              // ObjectNodeUsePointBlueprint's table returns this
                                                              // (folded return this);
    virtual ObjectNodeBlueprint *GetSnaptoPointBlueprint();   // new: slot 37 (+0x94) of the table for
                                                              // Graphics::IMemoryFootprint at 0x004137B0;
                                                              // ObjectNodeSnaptoPointBlueprint's table returns this
                                                              // (folded return this);
    virtual ObjectNodeBlueprint *GetEmitterTargetBlueprint(); // new: slot 38 (+0x98) of the table for
                                                              // Graphics::IMemoryFootprint at 0x004137B0;
                                                              // ObjectNodeEmitterTargetBlueprint's table returns this
                                                              // (folded return this);
    virtual ObjectNodeBlueprint *GetWeapontrailBlueprint();   // new: slot 39 (+0x9C) of the table for
                                                              // Graphics::IMemoryFootprint at 0x004137B0;
                                                              // ObjectNodeWeapontrailBlueprint's table returns this
                                                              // (folded return this);
    virtual ObjectNodeBlueprint *GetEmitterGroupBlueprint();  // new: slot 40 (+0xA0) of the table for
                                                              // Graphics::IMemoryFootprint at 0x004137B0;
                                                              // ObjectNodeEmitterGroupBlueprint's table returns this
                                                              // (folded return this);
    virtual ~ObjectNodeBlueprint();                           // 0x00571CA0
    virtual void GetMemoryFootprint(int *a, int *b);          // 0x00571990
    Math::VectorUA4f rotation;                                // +0x4, the rest rotation (ObjectNode copies it)
    char pad14[0x20 - 0x14];
    Math::Vector4f translation; // +0x20, the rest translation
                                // (ComputeBindMatrices 0x005718C3)
    Math::Vector4f scale;       // +0x30 (InitNode 0x0057226D)
    // Math::Matrix4x4f (structs.csv), held as floats until
    // GraphicsStructures/ObjectNode.h drops its own Math::Matrix4x4f: including
    // Math/Matrix4x4f.h here redefines it for ObjectNode.h's 117 includers.
    float bindMatrix[16];        // +0x40 (ComputeBindMatrices 0x005718E2)
    float bindInverseMatrix[16]; // +0x80 (ComputeBindMatrices
                                 // 0x00571905..0x00571926 movaps [esi+0x80..0xB0])
    ECBase::ECString name;       // +0xC0, constructor 0x00571F2B
    ECBase::ECString name2;      // +0xDC, constructor 0x00571F3B
    ECBase::ECDynArray<ObjectNodeBlueprint *> children;
    unsigned char soundMaterial; // +0x108
    char pad109[3];
    ECBase::ECDynArray<ModelExport> exportValues; // +0x10C
    Physics::RigidBodyPrototype *physicsDescription; // +0x11C (ObjectNode::CreatePhysicsActors)
    Graphics::Batch *drawBatch;                   // +0x120 (ObjectNode::GetDrawBatch)
    char pad124[0x130 - 0x124];
    ObjectNodeBlueprint(); // 0x00571ED0
    void InitNode(void *owner, void *context, void *node,
                  void *readerData); // 0x00572230
    // the address getters the exe shares between classes (folded get address 0x40,
    // _0x80, _0xC0)
    void *GetAddress_0x40();
    void *GetAddress_0x80();
    ECBase::ECString *GetAddress_0xC0();
    float *GetRestRotation();
    void ComputeBindMatrices(const Math::VectorUA4f &rotation, const Vector3 &position);
    void ComputeBindMatrices(const float *parentRotation4,
                             const float *parentPosition4); // 0x005718A0
    // matches the node tree to this blueprint tree, instantiating the children
    // the node lacks (Instantiate's arguments passed on)
    bool UpdateNodeTree(ObjectNode *node, char **a, Object *b, ObjectBlueprint *c,
                        Graphics::GraphicsDriver *d);                             // 0x00571670
    void BindExportValues(Object *target, ObjectNode *node); // 0x00571F90
    void AddExportBinding(Object *owner, void *source, void *destination,
                          unsigned char size); // 0x00571E20
};
} // namespace GraphicsStructures
typedef char ObjectNodeBlueprint_translation_at_0x20
    [offsetof(GraphicsStructures::ObjectNodeBlueprint, translation) == 0x20 ? 1 : -1];
typedef char ObjectNodeBlueprint_bindInverseMatrix_at_0x80
    [offsetof(GraphicsStructures::ObjectNodeBlueprint, bindInverseMatrix) == 0x80 ? 1 : -1];
typedef char ObjectNodeBlueprint_name_at_0xC0[offsetof(GraphicsStructures::ObjectNodeBlueprint, name) == 0xC0 ? 1 : -1];
typedef char
    ObjectNodeBlueprint_children_at_0xF8[offsetof(GraphicsStructures::ObjectNodeBlueprint, children) == 0xF8 ? 1 : -1];
typedef char ObjectNodeBlueprint_size_0x130[sizeof(GraphicsStructures::ObjectNodeBlueprint) == 0x130 ? 1 : -1];
