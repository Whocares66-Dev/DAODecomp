void __cdecl _invalid_parameter_noinfo();

namespace Input {
struct Binding {
    unsigned int index;
    int entrance;
    unsigned char place;
};
}

namespace std {
template<class T>
struct vector {
    int pad[4];
    void push_back(const T* v);
};
}

struct ByteVec {
    unsigned char* first;
    unsigned char* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    unsigned char& operator[](unsigned int i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};

namespace Pathfinding {
class MapAbstraction {
public:
    int unk0;
    int blockColumns;
    int blockRows;
    int pad0[6];
    ByteVec memory;
    int pad1[11];
    std::vector<Input::Binding> savedSuperPlaces;
    unsigned int BlockOffset(unsigned int index);
    int SuperBlockCells() { return unk0 + unk0; }
    void ToSub(int column, int row, int* outColumn, int* outRow) {
        *outColumn = (int)(column * 16.0 / (float)SuperBlockCells()),
        *outRow = (int)((float)row * 16.0 / (float)SuperBlockCells());
    }
    void ToSub2(int* v) { *v = (int)((*v * 16.0) / (float)(this->unk0 << 1)); }
    void OverrideSuperEntrancePlace(int superBlock, int superEntrance, int column, int row);
};
}

// FUNCTION: 0x00A4A8E0
void Pathfinding::MapAbstraction::OverrideSuperEntrancePlace(int superBlock, int superEntrance, int column, int row)
{
    unsigned int index = blockRows * blockColumns + superBlock;
    Input::Binding b;
    b.index = index;
    b.entrance = superEntrance;
    int twice = superEntrance * 2;
    b.place = memory[BlockOffset(index) + twice];
    savedSuperPlaces.push_back(&b);

    int half = (blockColumns + 1) / 2;
    int q = superBlock / half;
    int r = superBlock % half;
    column -= r * SuperBlockCells();
    row -= q * SuperBlockCells();
    ToSub(column, row, &column, &row);
    memory[BlockOffset(index) + twice] = (unsigned char)((row & 0xf) | (column << 4));
}
