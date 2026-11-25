#pragma once
#include <stddef.h>

namespace ECBase { class ECString; }

namespace GraphicsStructures {
class SpeedTreeModel;

// The shared SpeedTree library: the trees' models, wind tables and shared meshes.
// sizeof 0x21C: both allocations before its constructor 0x005365C0 are `push 0x21C` (exe_class.py: {540: 2}; 0x005C8A09).
// vftable 0x00AF75E4 (1 slot, through RTTI): the scalar deleting destructor 0x005369A0. The constructor stores it at +0
// (0x005365FF). Members are those the constructor builds in place (offsets from its `lea reg,[edi+N]`); what its
// callees' types are is not proven, so each stays a byte block with the constructor and its length.
class SpeedTreeLibrary {
public:
    SpeedTreeLibrary();  // 0x005365C0
    virtual ~SpeedTreeLibrary();  // slot 0, 0x005369A0 (scalar deleting), destructor body 0x005352A0
    bool IsAcceptingTrees() const;  // 0x0052BF90
    SpeedTreeModel* FindModelByName(const ECBase::ECString& name);  // 0x00532E60
    bool AddTree(ECBase::ECString& sptName, float size, float sizeVariance);  // 0x00536D30
    bool FinishLoading();  // 0x00537400
    void LoadWinds(void* windSettings);  // 0x005369C0

    char winds[0x14];  // +0x04: 5 elements of 4 bytes, __ehvec_ctor 0x008E6707 (0x005365FB), element constructor 0x0090A53C
    char extraWind[4];  // +0x18: constructor 0x0090A53C (0x0053660A)
    float field1C;  // +0x1C: fldz; fstp [edi+0x1C] (0x0053661A)
    char windMatrices[0x50];  // +0x20: 5 elements of 0x10, __ehvec_ctor 0x008E6707, element constructor 0x00535280 (0x0053662D)
    char rockAngles[0x50];  // +0x70: 5 elements of 0x10, element constructor 0x00535290 (0x0053664C)
    char rustleAngles[0x50];  // +0xC0: 5 elements of 0x10, element constructor 0x00535290 (0x0053666B)
    char leafAngles[0x50];  // +0x110: 5 elements of 0x10, element constructor 0x00535280 (0x0053668D)
    char pad160[0x1C4 - 0x160];  // +0x160: written in the constructor's loop (0x00536768 lea ecx,[edi+0x160]); layout not read
    char windPhases[0x10];  // +0x1C4: constructor 0x00534AA0 (0x005366B3)
    char branchMesh[8];  // +0x1D4: constructor 0x00534A70 (0x005366C8)
    char frondMesh[8];  // +0x1DC: constructor 0x00534A70 (0x005366DD)
    char leafCardMesh[8];  // +0x1E4: constructor 0x00534A70 (0x005366F2)
    char leafMeshMesh[8];  // +0x1EC: constructor 0x00534A70 (0x00536707)
    char models[0x10];  // +0x1F4: constructor 0x0040D610 (0x0053671C); the destructor 0x005352D9 reads [esi+0x1F8] as its begin pointer
    char field204[0x10];  // +0x204: constructor 0x0046C3B0 (0x00536733), sized 0x78 at 0x0053675F
    unsigned int flags;  // +0x214: 1 in the constructor (0x00536742); bit 0 cleared at 0x005376E7 (FinishLoading), tested in AddTree
    int field218;  // +0x218: zeroed at 0x0053676E
};
}
typedef char SpeedTreeLibrary_size[sizeof(GraphicsStructures::SpeedTreeLibrary) == 0x21C ? 1 : -1];
typedef char SpeedTreeLibrary_off[(offsetof(GraphicsStructures::SpeedTreeLibrary, models) == 0x1F4 && offsetof(GraphicsStructures::SpeedTreeLibrary, flags) == 0x214 && offsetof(GraphicsStructures::SpeedTreeLibrary, windPhases) == 0x1C4) ? 1 : -1];
