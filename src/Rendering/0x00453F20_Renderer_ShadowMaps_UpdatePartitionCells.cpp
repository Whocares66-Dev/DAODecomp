namespace Renderer {
namespace ShadowMaps {

class Partition {
public:
    bool SetCellAndCamera(void* cell, void* camera);
private:
    int pad0[0x6d0 / 4];
};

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
