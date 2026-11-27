#pragma once
// GraphicsStructures::ObjectNodeMeshBlueprint: an ObjectNodeBlueprint (0x130) for mesh / VFX mesh nodes.
// Size 0x1D0 (16-aligned; constructor 0x0057D7D0, destructor 0x0057CDB0, Instantiate 0x0057D010).
// Vftable 0x00AFA65C.
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include "Math/Vector4f.h"
#include <stddef.h>
#include <vector>

namespace Graphics { class RenderStream; }

namespace GraphicsStructures {
class MeshChunk;

class ObjectNodeMeshBlueprint : public ObjectNodeBlueprint {
public:
    ObjectNodeMeshBlueprint();                                                                                        // 0x0057D7D0
    virtual ~ObjectNodeMeshBlueprint();                                                                               // 0x0057CDB0
    virtual void GetMemoryFootprint(int* a, int* b);                                                                  // 0x0057CD50
    virtual ObjectNode* Instantiate(char** cursor, void* aux, Object* owner, Object* crustTarget,
                                    ObjectBlueprint* blueprint, int* driver);                                         // 0x0057D010
    virtual unsigned GetNodeSize();                                                                                   // 0x0057CEB0
    virtual void AttachToObject(void* a1, void* a2);                                                                  // 0x0057CC30
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);                                      // 0x0057D940
    virtual void CollectMaterialNames(std::vector<std::wstring>* names);                                              // 0x0057CF30
    virtual unsigned char GetUseVariationTint();                                                                      // 0x0057CF00
    virtual void CollectResourceFootprint(void* collector);                                                           // 0x0057CC70

    unsigned char GetByte_0x1A4();                                                                                    // 0x0057CED0
    unsigned char GetByte_0x1A8();                                                                                    // 0x0057CEE0
    unsigned char GetByte_0x1A9();                                                                                    // 0x0057CEF0

    ECBase::ECString name130;                                    // +0x130
    MeshChunk* boundingShape;                                    // +0x14C
    unsigned int vertexCount;                                    // +0x150
    unsigned int unk154;                                         // +0x154
    ECBase::ECString name158;                                    // +0x158
    Multithreading::SynchSafePointer<void> unk174;               // +0x174
    Multithreading::SynchSafePointer<void> unk17C;               // +0x17C
    Multithreading::SynchSafePointer<void> unk184;               // +0x184
    Multithreading::SynchSafePointer<void> unk18C;               // +0x18C
    Multithreading::SynchSafePointer<void> unk194;               // +0x194
    Graphics::RenderStream* indexBuffer;                         // +0x19C
    Graphics::RenderStream* vertexBuffer;                        // +0x1A0
    unsigned char unk1A4;                                        // +0x1A4
    unsigned char unk1A5;                                        // +0x1A5
    unsigned char unk1A6;                                        // +0x1A6
    unsigned char unk1A7;                                        // +0x1A7
    unsigned char unk1A8;                                        // +0x1A8
    unsigned char unk1A9;                                        // +0x1A9
    unsigned char unk1AA;                                        // +0x1AA
    unsigned char unk1AB;                                        // +0x1AB
    unsigned char unk1AC;                                        // +0x1AC
    unsigned char unk1AD;                                        // +0x1AD
    unsigned char unk1AE;                                        // +0x1AE
    unsigned char unk1AF;                                        // +0x1AF
    Math::Vector4f unk1B0;                                       // +0x1B0
    ECBase::ECDynArray<void*> unk1C0;                            // +0x1C0
};
}

typedef char ObjectNodeMeshBlueprint_o130[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, name130) == 0x130 ? 1 : -1];
typedef char ObjectNodeMeshBlueprint_o14C[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, boundingShape) == 0x14C ? 1 : -1];
typedef char ObjectNodeMeshBlueprint_o158[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, name158) == 0x158 ? 1 : -1];
typedef char ObjectNodeMeshBlueprint_o174[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, unk174) == 0x174 ? 1 : -1];
typedef char ObjectNodeMeshBlueprint_o19C[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, indexBuffer) == 0x19C ? 1 : -1];
typedef char ObjectNodeMeshBlueprint_o1A4[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, unk1A4) == 0x1A4 ? 1 : -1];
typedef char ObjectNodeMeshBlueprint_o1B0[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, unk1B0) == 0x1B0 ? 1 : -1];
typedef char ObjectNodeMeshBlueprint_o1C0[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, unk1C0) == 0x1C0 ? 1 : -1];
typedef char ObjectNodeMeshBlueprint_size[sizeof(GraphicsStructures::ObjectNodeMeshBlueprint) == 0x1D0 ? 1 : -1];
