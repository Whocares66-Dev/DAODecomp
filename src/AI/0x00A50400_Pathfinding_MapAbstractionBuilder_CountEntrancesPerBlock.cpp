namespace std {
template<class T> class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector() { if (first) operator delete(first); }
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    void resize(unsigned int n, T v);
};
}

namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[4];
    std::vector<int> listA;
    int unk10;
    std::vector<int> listB;
    int unk20;
    std::vector<int> listC;
    int blocksX;
    int blocksY;
    int blockSide;
    int blockArea;
    int unk40;
    void* gridPtr;
    int LabelBlockRegions(int blockColumn, int blockRow);
    int RemoveInteriorRegions(unsigned int col, int row);
    void CountEntrancesPerBlock();
};
}

void __cdecl _invalid_parameter_noinfo();

using namespace Pathfinding;

// FUNCTION: 0x00A50400
void MapAbstractionBuilder::CountEntrancesPerBlock()
{
    ((std::vector<int>*)(void*)this)->resize(blocksX * blocksY, 0);
    for (int col = 0; col < blocksX; ++col) {
        for (int row = 0; row < blocksY; ++row) {
            int idx = blocksX * row + col;
            if (!((unsigned int)idx < listA.size()))
                _invalid_parameter_noinfo();
            int* slot = listA.first + idx;
            *slot = LabelBlockRegions(col, row);
            idx = blocksX * row + col;
            if (!((unsigned int)idx < listA.size()))
                _invalid_parameter_noinfo();
            int* p = listA.first + idx;
            *p -= RemoveInteriorRegions(col, row);
        }
    }
}
