namespace Pathfinding {
class MapAbstraction {
public:
    int unk0;
    int blockColumns;
    int blockRows;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    unsigned int GetMaskWordCount();
};
}

// FUNCTION: 0x00A49D70
unsigned int Pathfinding::MapAbstraction::GetMaskWordCount()
{
    int* first = (int*)unk14;
    int size;
    if (first == 0) {
        size = 0;
    } else {
        size = (int)((int*)unk18 - first);
    }
    if (size == blockColumns * blockRows) {
        return 0;
    }
    return (unsigned int)(((blockColumns + 1) / 2) * ((blockRows - 1) / 2) + 1 + (blockColumns - 1) / 2);
}
