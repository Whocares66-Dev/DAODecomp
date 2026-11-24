#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECDynArray.h"
#include <string>
#include <xmmintrin.h>
namespace ECBase { class ECString; }
namespace Graphics { class Batch; }
namespace GraphicsStructures {
class Object;
class ObjectBlueprint;
class ObjectNode;
class ObjectNodeClothBlueprint;
class MeshChunk;
class PhysicsDescription;
class __declspec(align(16)) ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    virtual ObjectNode* Instantiate(char**, void*, Object*, Object*, ObjectBlueprint*, int*) = 0;
    virtual unsigned GetNodeSize() = 0;  // new: slot 3 (+0xC) of the table for Graphics::IMemoryFootprint at 0x008E17D6; pure virtual; named after its override GraphicsStructures::ObjectNodeAmbientLightBlueprint::GetNodeSize at 0x0055F440;
    virtual int GetTreeSize(int arg);  // new: slot 4 (+0x10) of the table for Graphics::IMemoryFootprint at 0x00571570;
    virtual int GetFilteredTreeSize();  // new: slot 5 (+0x14) of the table for Graphics::IMemoryFootprint at 0x005715F0;
    virtual /*?*/ void ResolveTargetNode(/* signature not read: see the disassembly */);  // new: slot 6 (+0x18) of the table for Graphics::IMemoryFootprint at 0x00738C90; named after its override GraphicsStructures::ObjectNodeEmitterBlueprint::ResolveTargetNode at 0x00560370;
    virtual void ApplyMorph(void*morphHandle, const void*weights, char apply);  // new: slot 7 (+0x1C) of the table for Graphics::IMemoryFootprint at 0x00572290;
    virtual void vf20();  // new: slot 8 (+0x20) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual void CollectMaterialNames(std::vector<std::wstring> *names);  // new: slot 9 (+0x24) of the table for Graphics::IMemoryFootprint at 0x00571AC0;
    virtual unsigned char GetUseVariationTint();  // new: slot 10 (+0x28) of the table for Graphics::IMemoryFootprint at 0x005C5E80; named after its override GraphicsStructures::ObjectNodeMeshBlueprint::GetUseVariationTint at 0x0057CF00;
    virtual void CollectResourceFootprint(void*collector);  // new: slot 11 (+0x2C) of the table for Graphics::IMemoryFootprint at 0x00571520;
    virtual void vf30();  // new: slot 12 (+0x30) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual bool vf34();  // new: slot 13 (+0x34) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual void vf38();  // new: slot 14 (+0x38) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual void vf3C();  // new: slot 15 (+0x3C) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual void vf40();  // new: slot 16 (+0x40) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual void vf44();  // new: slot 17 (+0x44) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual void vf48();  // new: slot 18 (+0x48) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual bool vf4C();  // new: slot 19 (+0x4C) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual void vf50();  // new: slot 20 (+0x50) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual void vf54();  // new: slot 21 (+0x54) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual void vf58();  // new: slot 22 (+0x58) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual void vf5C();  // new: slot 23 (+0x5C) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual void vf60();  // new: slot 24 (+0x60) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual void vf64();  // new: slot 25 (+0x64) of the table for Graphics::IMemoryFootprint at 0x005C5E80; no name known (Stub::ReturnFalse);
    virtual void vf68();  // new: slot 26 (+0x68) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual void vf6C();  // new: slot 27 (+0x6C) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual ObjectNodeBlueprint* vf70();  // new: slot 28 (+0x70) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual void vf74();  // new: slot 29 (+0x74) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual void vf78();  // new: slot 30 (+0x78) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual void vf7C();  // new: slot 31 (+0x7C) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual void vf80();  // new: slot 32 (+0x80) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual void vf84();  // new: slot 33 (+0x84) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual ObjectNodeClothBlueprint* GetClothBlueprint();  // new: slot 34 (+0x88) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual void vf8C();  // new: slot 35 (+0x8C) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual void vf90();  // new: slot 36 (+0x90) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual void vf94();  // new: slot 37 (+0x94) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual void vf98();  // new: slot 38 (+0x98) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual void vf9C();  // new: slot 39 (+0x9C) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual void vfA0();  // new: slot 40 (+0xA0) of the table for Graphics::IMemoryFootprint at 0x004137B0; no name known (Stub::ReturnZero);
    virtual ~ObjectNodeBlueprint();  // override: slot 0 (+0x0) of the table for Graphics::IMemoryFootprint;
    virtual void GetMemoryFootprint(int *a, int *b);  // override: slot 1 (+0x4) of the table for Graphics::IMemoryFootprint;
    float localRot[4];  // +0x4, the rest rotation (ObjectNode copies it when it is created)
    char pad14[0x20 - 0x14];
    __m128 translation;  // +0x20, the rest translation
    char pad30[0xb8 - 0x30];
    MeshChunk* meshChunk; // +0xB8, 0x00597B8B
    char pad_BC[4];
    std::wstring name; // +0xC0, constructor 0x00571F2B
    std::wstring name2; // +0xDC, constructor 0x00571F3B
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
    char pad108[0x11c - 0x108];
    PhysicsDescription* physicsDescription;  // +0x11C (ObjectNode::CreatePhysicsActors)
    Graphics::Batch* drawBatch;  // +0x120 (ObjectNode::GetDrawBatch)
    char pad124[0x130 - 0x124];
    ObjectNodeBlueprint();
    void InitNode(void*, void*, void*, void*);
    // the address getters the exe shares between classes (Stub::GetAddress_0x40, _0x80, _0xC0)
    void* GetAddress_0x40();
    void* GetAddress_0x80();
    ECBase::ECString* GetAddress_0xC0();
    float* GetRestRotation();
};
}
