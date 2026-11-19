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
    unsigned int BlockOffset(unsigned int index);
};
}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00A49DC0
unsigned int Pathfinding::MapAbstraction::BlockOffset(unsigned int index)
{
    int* first = blocksFirst;
    int size = (first == 0) ? 0 : (int)(blocksLast - first);
    if (first == 0 || index >= (unsigned int)size) {
        _invalid_parameter_noinfo();
    }
    unsigned int result = (unsigned short)((unsigned short*)blocksFirst)[index * 2];
    if (index >= (unsigned int)unkC) {
        result += 0x10000;
    }
    return result;
}
