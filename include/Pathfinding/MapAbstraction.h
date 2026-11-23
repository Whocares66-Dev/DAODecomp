#pragma once
#include <string.h>
#include "Gff4/StructReader.h"
void __cdecl _invalid_parameter_noinfo();
struct Word { unsigned int x; };
struct SuperPair { short hi; short lo; };
namespace Input { struct Binding { unsigned int index; int entrance; unsigned char place; }; }
namespace std {
template<class T> class vector {
public:
    void* proxy;
    T* first;
    T* last;
    T* end;
    vector(unsigned n, const T& value);
    vector(unsigned n, const T& value, int) { this->vector::vector(n, value); }
    vector() : first(0), last(0), end(0) {}
    vector(const vector& other) : first(0), last(0), end(0) { if (other.first) copy(other); }
    void copy(const vector&);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    vector& operator=(const vector&);
    void resize(unsigned int, T);
    void resize(unsigned int n) { resize(n, T()); }
    void resize(unsigned int, Word);
    void push_back(const T&);
    void push_back(const Input::Binding*);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last-first); }
    class const_iterator {
    public:
        const vector* owner;
        T* ptr;

        const_iterator(T* p, const vector* v) : owner(0) {
            if (!(v && v->first <= p && p <= v->last))
                _invalid_parameter_noinfo();
            owner = v;
            ptr = p;
        }

        const_iterator& operator+=(int n) {
            if (!owner)
                _invalid_parameter_noinfo();
            if (!(ptr + n <= owner->last && ptr + n >= owner->first))
                _invalid_parameter_noinfo();
            ptr += n;
            return *this;
        }

        const T& operator*() const {
            if (!owner)
                _invalid_parameter_noinfo();
            if (!(ptr < owner->last))
                _invalid_parameter_noinfo();
            return *ptr;
        }
    };

    class iterator : public const_iterator {
    public:
        iterator(T* p, const vector* v) : const_iterator(p, v) {}
        iterator& operator+=(int n) {
            const_iterator::operator+=(n);
            return *this;
        }
        iterator& operator-=(int n) { return *this += -n; }
        iterator operator-(int n) const {
            iterator tmp = *this;
            return tmp -= n;
        }
        T& operator*() const { return const_cast<T&>(const_iterator::operator*()); }
    };

    iterator end_it() { return iterator(last, this); }
    iterator insert(iterator where, const T& value);
    unsigned capacity() const { return first ? end - first : 0; }
    void append(const T& value) {
        if (size() < capacity()) {
            T* p = last;
            *p = value;
            last = p + 1;
        } else {
            insert(end_it(), value);
        }
    }
    T& back() { return *(end_it() - 1); }
    unsigned int size() { return first == 0 ? 0 : (unsigned int)(last-first); }
    bool empty() const { return size() == 0; }
    void pop_back() { if (!empty()) --last; }
    T& operator[](unsigned int i) { if (!(i < (first == 0 ? 0 : (unsigned int)(last-first)))) _invalid_parameter_noinfo(); return first[i]; }
};
}
namespace Pathfinding {
class MapAbstraction;
struct Grid {
    int pad[8];
    union { int width; int columns; };
    union { int height; int rows; };
    char pad28[0x14];
    unsigned char* cells;
    short* heights;
    unsigned char* soundData;
    unsigned char* lightSubsets8;
    unsigned short* lightSubsets16;
    int lightSubsetShift;
    MapAbstraction* abstraction;  // +0x54
    bool ownsArrays;
    ~Grid();
    void SetAbstraction(void* mapAbstraction);
};
struct Block { unsigned short offset; unsigned char entranceCount; unsigned char unk3; };
struct FloodBits { int bitCount; std::vector<unsigned int> words; FloodBits() : bitCount(0) {} };
class MapAbstraction {
public:
    ~MapAbstraction() throw();
    int HasSecondLevel();
    void Free();
    int BlockOfCell(int column, int row);
    int SuperBlockCells();
    int EntranceCount(int block);
    int ParentBlock(int block);
    unsigned int GetMaskWordCount();
    unsigned int BlockOffset(unsigned int index);
    void EntranceCell(int block, int entrance, int* outColumn, int* outRow);
    int ParentEntrance(int block, int k);
    void SuperEntranceCell(int block, int entrance, int* outColumn, int* outRow);
    void FindChildEntrance(int superBlock, int superEntrance, int* outBlock, int* outEntrance);
    int EdgesEnd(int block, int offset);
    int EdgesBegin(unsigned int index, unsigned int count);
    void RestoreEntrancePlaces();
    void RestoreSuperEntrancePlaces();
    MapAbstraction(Grid* grid, int sectorSize, const std::vector<void*>& sectors, const std::vector<unsigned char>& memory);
    MapAbstraction(const Grid* g, int bs, const Block* b, unsigned int n, const unsigned char* m, unsigned int mn);
    void OverrideEntrancePlace(int block, int entrance, int column, int row);
    void ToSub(int column, int row, int* outColumn, int* outRow) {
        *outColumn = (int)(column * 16.0 / (float)(unk0 + unk0)),
        *outRow = (int)((float)row * 16.0 / (float)(unk0 + unk0));
    }
    void ToSub2(int* v) { *v = (int)((*v * 16.0) / (float)(this->blockSize << 1)); }
    void OverrideSuperEntrancePlace(int superBlock, int superEntrance, int column, int row);
    MapAbstraction(Grid* grid, int sectorSize, void* const* blocks, unsigned int blockCount, const unsigned char* memory, unsigned int memorySize);
    static MapAbstraction* Load(Gff4::StructReader* sr, Grid* param2);
    unsigned int EdgesEnd(unsigned int index, unsigned int count);
    void Neighbours(int block, int k, std::vector<unsigned int>* volatile out);
    void SuperNeighbours(int block, int entrance, std::vector<SuperPair>* out);
    int FloodFindRegion(int column, int row, int block);
    int RegionOfCell(int column, int row);
    union { int blockSize; int unk0; };
    int blockColumns;
    int blockRows;
    union { int wrapIndex; int unkC; };
    std::vector<Block> blocks;
    std::vector<unsigned char> memory;
    const Grid* grid;
    FloodBits floodVisited;
    std::vector<Input::Binding> savedPlaces;
    std::vector<Input::Binding> savedSuperPlaces;
};
}

