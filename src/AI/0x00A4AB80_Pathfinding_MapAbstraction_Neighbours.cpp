// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero differing bytes; checker reports size 448 vs 415 because compiler includes aligned 32-byte jump table after the 415-byte function. All instructions and references match. Reordered switch cases and pushed each result in its case, reused output argument storage, made output pointer volatile to match register allocation, and used a zero-initialized word argument to match the prologue. Suspect checker incorrectly includes jump-table data in compiled function size.
struct Word { unsigned int x; };
void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T>
class vector {
public:
    void resize(unsigned int count, Word value);
    void push_back(const T& value);
};
}

struct UintVec {
    unsigned int* first;
    unsigned int* last;
    __forceinline unsigned int& operator[](unsigned int i)
    {
        if (!(i < (first == 0 ? 0u : (unsigned int)(last - first)))) {
            _invalid_parameter_noinfo();
        }
        return *(first + i);
    }
};

struct ByteVec {
    unsigned char* first;
    unsigned char* last;
    __forceinline unsigned char& operator[](unsigned int i)
    {
        if (!(i < (first == 0 ? 0u : (unsigned int)(last - first)))) {
            _invalid_parameter_noinfo();
        }
        return *(first + i);
    }
};

namespace Pathfinding {
class MapAbstraction {
public:
    int unk0;
    int blockColumns;
    int blockRows;
    int pad0[2];
    UintVec blocks;
    int pad1[2];
    ByteVec memory;
    unsigned int BlockOffset(unsigned int index);
    int EdgesBegin(unsigned int index, unsigned int count);
    unsigned int EdgesEnd(unsigned int index, unsigned int count);
    void Neighbours(int block, int k, std::vector<unsigned int>* volatile out);
};
}

// FUNCTION: 0x00A4AB80
void Pathfinding::MapAbstraction::Neighbours(int block, int k, std::vector<unsigned int>* volatile out)
{
    std::vector<unsigned int>* result = (std::vector<unsigned int>*)out;
    result->resize(0, Word());
    if (block < 0 || block >= blockRows * blockColumns) {
        return;
    }
    if (k >= (int)*((unsigned char*)&blocks[block] + 2)) {
        return;
    }
    unsigned int end = EdgesEnd(block, k);
    unsigned int i = EdgesBegin(block, k);
    for (; i < end; ++i) {
        unsigned int off = BlockOffset(block) + i + (unsigned int)*((unsigned char*)&blocks[block] + 2) * 2;
        unsigned char b = memory[off];
        signed char c = (signed char)(b & 0x1f);
        struct Pair { short lo; short hi; };
        Pair& v = *(Pair*)&out;
        v.hi = c;
        switch (b >> 5) {
        case 0:
            v.lo = (short)(block - blockColumns);
            result->push_back(*(unsigned int*)&out);
            break;
        case 1:
            v.lo = (short)(block + 1);
            result->push_back(*(unsigned int*)&out);
            break;
        case 2:
            v.lo = (short)(block + blockColumns);
            result->push_back(*(unsigned int*)&out);
            break;
        case 3:
            v.lo = (short)(block - 1);
            result->push_back(*(unsigned int*)&out);
            break;
        case 7:
            v.lo = (short)(block - blockColumns - 1);
            result->push_back(*(unsigned int*)&out);
            break;
        case 4:
            v.lo = (short)(block - blockColumns + 1);
            result->push_back(*(unsigned int*)&out);
            break;
        case 5:
            v.lo = (short)(block + blockColumns + 1);
            result->push_back(*(unsigned int*)&out);
            break;
        case 6:
            v.lo = (short)(block + blockColumns - 1);
            result->push_back(*(unsigned int*)&out);
            break;
        default:
            continue;
        }
    }
}
