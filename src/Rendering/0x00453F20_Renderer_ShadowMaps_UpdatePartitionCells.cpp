#include "Renderer/ShadowMaps/Partition.h"
namespace Renderer {
namespace ShadowMaps {


extern int s_partitionCount;
extern Partition* s_partitions;
extern float s_unusedArgument;

// FUNCTION: 0x00453F20
void __cdecl UpdatePartitionCells(void* cell)
{
    static int s_freezePartitionCells;
    if (cell != 0 && s_freezePartitionCells == 0 && s_partitionCount == 2) {
        s_partitions->SetCellAndCamera(&s_unusedArgument, cell);
        ((Partition*)((char*)s_partitions + 0x6d0))->SetCellAndCamera(&s_unusedArgument, cell);
    }
}

}
}
