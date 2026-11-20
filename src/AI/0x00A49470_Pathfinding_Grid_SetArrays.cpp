// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4, 0 bytes differ. NAME: 0x00A48FB0 library name Pathfinding::FindSubsetShift cannot be right as a free function: the caller sets ecx=this and calls it with 4 stack args (ret 0x10), i.e. a thiscall member of Grid. Declared as Grid::FindSubsetShift (bytes match); checker still wants the free name. A free __thiscall cannot be declared in C++ (C3865). Library should name it Pathfinding::Grid::FindSubsetShift. Also 0x004136c0 (operator_delete thunk) is called in the original; I call ECMemory::Free (0x004B9080) and the checker reports 0x4136c0 unnamed, so the thunk name is ECMemory::operator_delete per Ghidra.
namespace ECMemory {
void __cdecl Free(void* p);
}

namespace Pathfinding {

struct Grid {
    char pad0[0x20];
    int columns;            // +0x20
    int rows;               // +0x24
    int lightSubsetColumns; // +0x28
    int lightSubsetRows;    // +0x2c
    char pad1[0xc];
    unsigned char* cells;        // +0x3c
    short* heights;              // +0x40
    unsigned char* soundData;    // +0x44
    unsigned char* lightSubsets8; // +0x48
    unsigned short* lightSubsets16; // +0x4c
    int lightSubsetShift;        // +0x50
    char pad2[0x4];
    bool ownsArrays;             // +0x58

    bool FindSubsetShift(unsigned int count, int rows, int columns, int* outShift);
    void SetArrays(unsigned char* cells, short* heights, unsigned char* soundData,
                   unsigned char* lightSubsets8, unsigned short* lightSubsets16,
                   unsigned int lightCount);
};
}

// FUNCTION: 0x00A49470
void Pathfinding::Grid::SetArrays(unsigned char* cells, short* heights, unsigned char* soundData,
                                  unsigned char* lightSubsets8, unsigned short* lightSubsets16,
                                  unsigned int lightCount)
{
    if (ownsArrays == true) {
        ownsArrays = false;
        if (this->soundData != 0) {
            ECMemory::Free(this->soundData);
            this->soundData = 0;
        }
        if (this->lightSubsets8 != 0) {
            ECMemory::Free(this->lightSubsets8);
            this->lightSubsets8 = 0;
        }
        if (this->lightSubsets16 != 0) {
            ECMemory::Free(this->lightSubsets16);
            this->lightSubsets16 = 0;
        }
        if (this->heights != 0) {
            ECMemory::Free(this->heights);
            this->heights = 0;
        }
        if (this->cells != 0) {
            ECMemory::Free(this->cells);
            this->cells = 0;
        }
    }
    this->cells = cells;
    this->heights = heights;
    this->soundData = soundData;
    this->lightSubsets8 = lightSubsets8;
    this->lightSubsets16 = lightSubsets16;
    if (!this->FindSubsetShift(lightCount, rows, columns, &lightSubsetShift)) {
        this->lightSubsets8 = 0;
        this->lightSubsets16 = 0;
        return;
    }
    lightSubsetRows = rows >> lightSubsetShift;
    lightSubsetColumns = columns >> lightSubsetShift;
}
