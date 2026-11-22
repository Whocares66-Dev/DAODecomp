#include "../../include/Pathfinding/PathBase.h"

namespace ECMemory {
void operator_delete(void* p);
}

namespace Pathfinding {
struct PathVec {
    void* first;
    void* last;
    void* end;
    __forceinline void Tidy() {
        if (first != 0) {
            ECMemory::operator_delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
};
}

extern float DAT_00AE2E00;

#include <stddef.h>
namespace {
typedef Pathfinding::PathBase StdLayoutClass0;
typedef char StdOffset0_flag0[offsetof(StdLayoutClass0, flag0) == 0x0 ? 1 : -1];
typedef char StdOffset0_flag1[offsetof(StdLayoutClass0, flag1) == 0x1 ? 1 : -1];
typedef char StdOffset0_pad_0002[offsetof(StdLayoutClass0, pad_0002) == 0x2 ? 1 : -1];
typedef char StdOffset0_vecA[offsetof(StdLayoutClass0, vecA) == 0x4 ? 1 : -1];
typedef char StdOffset0_vecB[offsetof(StdLayoutClass0, vecB) == 0x14 ? 1 : -1];
typedef char StdOffset0_unk24[offsetof(StdLayoutClass0, unk24) == 0x24 ? 1 : -1];
typedef char StdOffset0_unk28[offsetof(StdLayoutClass0, unk28) == 0x28 ? 1 : -1];
typedef char StdOffset0_unk2C[offsetof(StdLayoutClass0, unk2C) == 0x2C ? 1 : -1];
typedef char StdOffset0_unk30[offsetof(StdLayoutClass0, unk30) == 0x30 ? 1 : -1];
typedef char StdOffset0_unk34[offsetof(StdLayoutClass0, unk34) == 0x34 ? 1 : -1];
typedef char StdOffset0_unk38[offsetof(StdLayoutClass0, unk38) == 0x38 ? 1 : -1];
typedef char StdOffset0_unk3C[offsetof(StdLayoutClass0, unk3C) == 0x3C ? 1 : -1];
typedef char StdOffset0_unk40[offsetof(StdLayoutClass0, unk40) == 0x40 ? 1 : -1];
typedef char StdOffset0_unk44[offsetof(StdLayoutClass0, unk44) == 0x44 ? 1 : -1];
typedef char StdOffset0_unk48[offsetof(StdLayoutClass0, unk48) == 0x48 ? 1 : -1];
typedef char StdOffset0_unk4C[offsetof(StdLayoutClass0, unk4C) == 0x4C ? 1 : -1];
typedef char StdOffset0_unk50[offsetof(StdLayoutClass0, unk50) == 0x50 ? 1 : -1];
typedef char StdOffset0_unk54[offsetof(StdLayoutClass0, unk54) == 0x54 ? 1 : -1];
typedef char StdOffset0_unk58[offsetof(StdLayoutClass0, unk58) == 0x58 ? 1 : -1];
typedef char StdOffset0_unk5C[offsetof(StdLayoutClass0, unk5C) == 0x5C ? 1 : -1];
typedef char StdOffset0_unk60[offsetof(StdLayoutClass0, unk60) == 0x60 ? 1 : -1];
typedef char StdOffset0_unk64[offsetof(StdLayoutClass0, unk64) == 0x64 ? 1 : -1];
typedef char StdOffset0_unk68[offsetof(StdLayoutClass0, unk68) == 0x68 ? 1 : -1];
}

// From src/AI/0x00A477B0_Pathfinding_PathBase_PathBase.cpp
// FUNCTION: 0x00A477B0
Pathfinding::PathBase::~PathBase()
{
}

// From src/AI/0x00A48220_Pathfinding_PathBase_PathBase.cpp
// FUNCTION: 0x00A48220
Pathfinding::PathBase::PathBase()
{
    unk50 = 0.0f;
    unk54 = 0.0f;
    unk58 = 0.0f;
    unk60 = 0.0f;
    unk64 = 0.0f;
    unk68 = 0.0f;
    double value = DAT_00AE2E00;
    flag0 = false;
    unk38 = (float)value;
    flag1 = false;
    unk30 = 0;
    unk34 = 0;
    unk2C = 0;
    unk28 = 0;
    unk40 = 0;
    unk3C = 0;
    unk24 = 0;
    unk48 = 0;
    vecA.resize(0, 0);
    vecB.resize(0, 0);
}
