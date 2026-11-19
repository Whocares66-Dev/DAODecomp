namespace Pathfinding {
struct BlockList {
    int* first;
    int* last;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
};

class MapAbstraction {
public:
    int unk0;
    int blockColumns;
    int blockRows;
    int unkC;
    int unk10;
    BlockList blocks;
    int EntranceCount(int block);
};
}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00A49CC0
int Pathfinding::MapAbstraction::EntranceCount(int block)
{
    if (block >= 0 && block < blockRows * blockColumns) {
        if (!((unsigned)block < blocks.size())) {
            _invalid_parameter_noinfo();
        }
        return ((unsigned char*)blocks.first)[block * 4 + 2];
    }
    return -1;
}
