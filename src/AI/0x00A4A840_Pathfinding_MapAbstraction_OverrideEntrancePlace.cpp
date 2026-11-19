void __cdecl _invalid_parameter_noinfo();

namespace Input {
struct Binding;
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
    int blockSize;
    int blockColumns;
    int blockRows;
    int unkC;
    int unk10;
    int* blocksFirst;
    int* blocksLast;
    int pad1[2];
    ByteVec memory;
    int pad2[7];
    std::vector<Input::Binding> savedPlaces;
    unsigned int BlockOffset(unsigned int index);
    void OverrideEntrancePlace(int block, int entrance, int column, int row);
};
}

// FUNCTION: 0x00A4A840
void Pathfinding::MapAbstraction::OverrideEntrancePlace(int block, int entrance, int column, int row)
{
    struct Place { int block; int entrance; unsigned char old; } place;
    place.block = block;
    place.entrance = entrance;
    place.old = memory[BlockOffset(block) + entrance * 2];
    memory[BlockOffset(block) + entrance * 2] = (unsigned char)(row % blockSize * blockSize + column % blockSize);
    savedPlaces.push_back((const Input::Binding*)&place);
}
