#pragma once
namespace Graphics { class GraphicsDriver; }
// GraphicsStructures::ModelHierarchyReader: the GFF4 model-hierarchy reader, a
// stack local of the model loaders (never allocated): 0x2C bytes. In
// 0x0057A870's frame the two reader slots are 0x2C apart (ECX = ESP+0x44 at
// 0x0057A8A3 and ESP+0x70 at 0x0057A975), and the members end at the 8-byte
// SynchSafePointer at +0x24.
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include <stddef.h>

namespace Gff4
{
class StructReader;
}
namespace GraphicsStructures
{
class AgeMapKey;
class ObjectBlueprint;
class ObjectNodeBlueprint;
class ObjectNodeClothBlueprint;
class ObjectNodeEmitterBlueprint;
class ObjectNodeMeshBlueprint;
class ObjectNodeLightProbeBlueprint;
class SpawnVolumeMesh;

class ModelHierarchyReader
{
  public:
    enum NodeType
    {
        kNodeRoot = 0,
        kNodeBone = 1,
        kNodeMesh = 2,
        kNodePointLight = 3,
        kNodeAmbientLight = 4,
        kNodeLightProbe = 5,
        kNodeLightProbeIrradiance = 6,
        kNodeLightProbeEnvMap = 7,
        kNodeEmitter = 8,
        kNodeAgeMaps = 9,
        kNodeSpawnVolume = 11,
        kNodeTerrain = 12,
        kNodeCloth = 13,
        kNodeClothMeshGroup = 14,
        kNodeClothAttachment = 15,
        kNodeCrust = 23,
        kNodeSnaptoOrUsePoint = 25,
        kNodeEmitterTarget = 26,
        kNodeEmitterAttachments = 27,
        kNodeWeapontrail = 28,
        kNodeEmitterGroup = 29,
        kNodeEmitterSplatParams = 30
    };

    ModelHierarchyReader(Graphics::GraphicsDriver *arg);                                 // 0x00590C80
    ~ModelHierarchyReader();                                                // 0x00576060
    ObjectBlueprint *ReadObjectBlueprint(Gff4::StructReader *structReader); // 0x00595E90
    bool ReadGff4(const void *image, unsigned int size);                    // 0x00596830
    bool LoadModelHierarchy(ECBase::ECString *id);                                      // 0x005968B0
    bool ReadExport(Gff4::StructReader *structReader,
                    ObjectNodeBlueprint *nodeBlueprint); // 0x0058F690
    bool ReadLightProbeEnvMapNode(Gff4::StructReader *structReader,
                                  ObjectNodeLightProbeBlueprint *blueprint); // 0x0058E5D0
    bool ReadLightProbeIrradianceNode(Gff4::StructReader *structReader,
                                      ObjectNodeLightProbeBlueprint *blueprint); // 0x0058E6B0
    bool ReadClothMeshGroup(Gff4::StructReader *structReader,
                            ObjectNodeClothBlueprint *clothBlueprint); // 0x0058ECE0
    bool ReadClothAttachment(Gff4::StructReader *structReader,
                             ObjectNodeClothBlueprint *clothBlueprint); // 0x0058F3E0
    bool ReadClothAttachmentList(Gff4::StructReader *structReader,
                                 ObjectNodeClothBlueprint *clothBlueprint); // 0x00590B90
    bool ReadEmitterAttachments(Gff4::StructReader *structReader,
                                ObjectNodeEmitterBlueprint *node); // 0x0058E8F0
    bool ReadNodeAgeMaps(Gff4::StructReader *structReader, ObjectNodeEmitterBlueprint *node,
                         ECBase::ECDynArray<AgeMapKey> *ageMapVector); // 0x0058EB90
    // ret 8: the body never reads ecx, but every caller loads it with the reader.
    bool ReadAgeMapElement(Gff4::StructReader *structReader, AgeMapKey *element); // 0x0058D0A0
    bool ReadEmitterSplatParams(Gff4::StructReader *structReader,
                                ObjectNodeEmitterBlueprint *emitterBlueprint); // 0x005902D0
    bool ReadSpawnVolume(Gff4::StructReader *structReader,
                         ObjectNodeEmitterBlueprint *emitterBlueprint); // 0x00590740
    // ret 8: the body never reads ecx, but every caller loads it with the reader.
    bool ReadSpawnVolumeMeshData(Gff4::StructReader *structReader, SpawnVolumeMesh *mesh); // 0x0058F8E0
    bool ReadNodeScale(Gff4::StructReader *structReader, ObjectNodeBlueprint *node);       // 0x0058CFB0
    bool ReadNodeTranslation(Gff4::StructReader *structReader,
                             ObjectNodeBlueprint *node); // 0x0058CB40
    bool ReadNodeRotation(Gff4::StructReader *structReader,
                          ObjectNodeBlueprint *node); // 0x0058CF60
    // ret 0xC: the reader and the 8-byte blueprint pointer by value; the body
    // never reads ecx, but every caller loads it with the reader.
    bool ReadNodeBoundingBox(Gff4::StructReader *structReader,
                             Multithreading::SynchSafePointer<ObjectBlueprint> blueprint); // 0x0058D2F0
    ObjectNodeBlueprint *ReadEmitterTargetBlueprint(Gff4::StructReader *structReader);     // 0x00595A90
    ObjectNodeBlueprint *ReadBoneBlueprint(Gff4::StructReader *structReader);              // 0x00595610
    ObjectNodeBlueprint *ReadMeshBlueprint(Gff4::StructReader *structReader);              // 0x00594D40
    ObjectNodeBlueprint *ReadPointLightBlueprint(Gff4::StructReader *structReader);        // 0x005946F0
    ObjectNodeBlueprint *ReadAmbientLightBlueprint(Gff4::StructReader *structReader);      // 0x005942F0
    ObjectNodeBlueprint *ReadLightProbeBlueprint(Gff4::StructReader *structReader);        // 0x00593F20
    ObjectNodeBlueprint *ReadEmitterBlueprint(Gff4::StructReader *structReader);           // 0x00592C60
    ObjectNodeBlueprint *ReadTerrainBlueprint(Gff4::StructReader *structReader);           // 0x005927B0
    ObjectNodeBlueprint *ReadClothBlueprint(Gff4::StructReader *structReader);             // 0x005918A0
    ObjectNodeBlueprint *ReadCrustBlueprint(Gff4::StructReader *structReader);             // 0x00591460
    ObjectNodeBlueprint *ReadEmitterGroupBlueprint(Gff4::StructReader *structReader);      // 0x00591070
    ObjectNodeBlueprint *ReadUsePointBlueprint(Gff4::StructReader *structReader);          // 0x00590CF0
    ObjectNodeBlueprint *ReadSnaptoPointBlueprint(Gff4::StructReader *structReader);       // 0x0058FF50
    ObjectNodeBlueprint *ReadWeapontrailBlueprint(Gff4::StructReader *structReader);       // 0x0058FAC0
    Multithreading::SynchSafePointer<ObjectBlueprint> GetBlueprint();                // 0x0057A510: the pointer at +0x24
    bool FinishBlueprint(Multithreading::SynchSafePointer<ObjectBlueprint> *handle); // 0x00596540
    bool FinishOwnBlueprint();                                                       // 0x00596820
    bool VisitNodeChildren(ObjectNodeBlueprint *volatile node);                      // 0x0058CBD0
    bool VisitChildNode(ObjectNodeBlueprint *node);                                  // 0x0058C1C0
    bool VisitChildNodeAndFinish(GraphicsStructures::ObjectNodeBlueprint *node);                                        // 0x0058C1A0
    bool VisitLightProbeNode(ObjectNodeLightProbeBlueprint *probeNode);              // 0x0058C940
    bool VisitMeshNode(ObjectNodeMeshBlueprint *meshNode);                                              // 0x0058C850

    ECBase::ECDynArray<ECBase::ECString> names;                  // +0x0 (0x10 bytes)
    ECBase::ECDynArray<NodeType> fieldIds;                       // +0x10 (0x10 bytes)
    Graphics::GraphicsDriver *driver;                                                   // +0x20: the constructor's argument
    Multithreading::SynchSafePointer<ObjectBlueprint> blueprint; // +0x24 (8 bytes)
};
} // namespace GraphicsStructures
typedef char ModelHierarchyReader_size[sizeof(GraphicsStructures::ModelHierarchyReader) == 0x2C ? 1 : -1];
typedef char ModelHierarchyReader_o10[offsetof(GraphicsStructures::ModelHierarchyReader, fieldIds) == 0x10 ? 1 : -1];
typedef char ModelHierarchyReader_o20[offsetof(GraphicsStructures::ModelHierarchyReader, driver) == 0x20 ? 1 : -1];
typedef char ModelHierarchyReader_o24[offsetof(GraphicsStructures::ModelHierarchyReader, blueprint) == 0x24 ? 1 : -1];
