namespace Pathfinding {
class MapAbstraction {
public:
    int unk0;
    int blockColumns;
    int blockRows;
    int unkC;
    int unk10;
    int* blocksFirst;
    int* blocksLast;
    int HasSecondLevel();
};
}

// FUNCTION: 0x00A45CD0
int Pathfinding::MapAbstraction::HasSecondLevel()
{
    int* first = blocksFirst;
    int size;
    if (first == 0) {
        size = 0;
    } else {
        size = (int)(blocksLast - first);
    }
    return (size != blockRows * blockColumns) ? 1 : 0;
}
