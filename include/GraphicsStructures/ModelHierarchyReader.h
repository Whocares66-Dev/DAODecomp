#pragma once
// GraphicsStructures::ModelHierarchyReader: the GFF4 model-hierarchy reader, a stack local of the model loaders (never
// allocated): 0x2C bytes. In 0x0057A870's frame the two reader slots are 0x2C apart (ECX = ESP+0x44 at 0x0057A8A3 and
// ESP+0x70 at 0x0057A975), and the members end at the 8-byte SynchSafePointer at +0x24.
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include <stddef.h>

namespace Gff4 { class StructReader; }
namespace GraphicsStructures {
class ObjectBlueprint;
class ObjectNodeBlueprint;
class ObjectNodeClothBlueprint;
class ObjectNodeLightProbeBlueprint;

class ModelHierarchyReader {
public:
    ModelHierarchyReader(unsigned int arg);  // 0x00590C80
    ~ModelHierarchyReader();  // 0x00576060
    bool ReadGff4(const void* image, unsigned int size);  // 0x00596830
    bool LoadModelHierarchy(void* id);  // 0x005968B0
    bool ReadExport(Gff4::StructReader* structReader, void* nodeBlueprint);  // 0x0058F690
    bool ReadLightProbeEnvMapNode(Gff4::StructReader* structReader, ObjectNodeLightProbeBlueprint* blueprint);  // 0x0058E5D0
    bool ReadClothAttachment(Gff4::StructReader* structReader, ObjectNodeClothBlueprint* clothBlueprint);  // 0x0058F3E0
    bool ReadClothAttachmentList(Gff4::StructReader* structReader, ObjectNodeClothBlueprint* clothBlueprint);  // 0x00590B90
    Multithreading::SynchSafePointer<ObjectBlueprint> GetBlueprint();  // 0x0057A510: the pointer at +0x24
    bool FinishBlueprint(void* handle);  // 0x00596540
    bool FinishOwnBlueprint();  // 0x00596820
    bool VisitChildNode(void* node);  // 0x0058C1C0
    bool VisitChildNodeAndFinish(void* node);  // 0x0058C1A0
    bool VisitLightProbeNode(void* probeNode);  // 0x0058C940
    bool VisitMeshNode(void* meshNode);  // 0x0058C850
    bool VisitNodeChildren(ObjectNodeBlueprint* volatile node);  // 0x0058CBD0

    ECBase::ECDynArray<ECBase::ECString> names;  // +0x0 (0x10 bytes)
    ECBase::ECDynArray<void*> ptrs;  // +0x10 (0x10 bytes)
    int unk20;  // +0x20: the constructor's argument
    Multithreading::SynchSafePointer<ObjectBlueprint> blueprint;  // +0x24 (8 bytes)
};
}
typedef char ModelHierarchyReader_size[sizeof(GraphicsStructures::ModelHierarchyReader) == 0x2C ? 1 : -1];
typedef char ModelHierarchyReader_o10[offsetof(GraphicsStructures::ModelHierarchyReader, ptrs) == 0x10 ? 1 : -1];
typedef char ModelHierarchyReader_o20[offsetof(GraphicsStructures::ModelHierarchyReader, unk20) == 0x20 ? 1 : -1];
typedef char ModelHierarchyReader_o24[offsetof(GraphicsStructures::ModelHierarchyReader, blueprint) == 0x24 ? 1 : -1];
