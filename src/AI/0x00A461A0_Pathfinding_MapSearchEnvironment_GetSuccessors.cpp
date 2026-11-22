#include "Pathfinding/SearchEnvironment.h"

namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

namespace Pathfinding {
class Grid {
public:
    bool CanStep(unsigned fromRow, unsigned fromColumn, unsigned toRow, unsigned toColumn);
    int CellRingCounter(int row, int col);
    unsigned char CellKind(int row, int column);
};

class MapSearchEnvironment : public SearchEnvironment {
public:
    virtual void GetSuccessors(unsigned node, void* outNodes);
};
}

// FUNCTION: 0x00A461A0
void Pathfinding::MapSearchEnvironment::GetSuccessors(unsigned node, void* outNodes) {

    std::vector<unsigned>* out = (std::vector<unsigned>*)outNodes;
    int col = node >> 16;
    int row = node & 65535;
    int toRow, toCol;
    bool east = false, west = false, south = false, eastDoor = false, westDoor = false, southDoor = false, northDoor = false;
    toRow = row;
    toCol = col+1;
    if (((Grid*)field_0xC)->CanStep(row, col, toRow, toCol) && (!field_0x4 || !((Grid*)field_0xC)->CellRingCounter(toRow, toCol))) {
        east = true;
        node = ((col+1)<<16)|row;
        out->push_back(node);
        if (((Grid*)field_0xC)->CellKind(toRow, toCol) == 7) eastDoor = true;
    }
    toRow = row;
    toCol = col-1;
    if (((Grid*)field_0xC)->CanStep(row, col, toRow, toCol) && (!field_0x4 || !((Grid*)field_0xC)->CellRingCounter(toRow, toCol))) {
        west = true;
        node = ((col-1)<<16)|row;
        out->push_back(node);
        if (((Grid*)field_0xC)->CellKind(toRow, toCol) == 7) westDoor = true;
    }
    toRow = row+1;
    toCol = col;
    if (((Grid*)field_0xC)->CanStep(row, col, toRow, toCol) && (!field_0x4 || !((Grid*)field_0xC)->CellRingCounter(toRow, toCol))) {
        node = (col<<16)|(row+1);
        south = true;
        out->push_back(node);
        if (((Grid*)field_0xC)->CellKind(toRow, toCol) == 7) southDoor = true;
    }
    toRow = row-1;
    toCol = col;
    if (((Grid*)field_0xC)->CanStep(row, col, toRow, toCol) && (!field_0x4 || !((Grid*)field_0xC)->CellRingCounter(toRow, toCol))) {
        node = (col<<16)|(row-1);
        out->push_back(node);
        if (((Grid*)field_0xC)->CellKind(row-1,col) == 7) northDoor = true;
        toRow = row-1;
        toCol = col-1;
        if (west && !northDoor && !westDoor && ((Grid*)field_0xC)->CanStep(row, col, toRow, toCol) && (!field_0x4 || !((Grid*)field_0xC)->CellRingCounter(toRow, toCol))) {
            node = ((col-1)<<16)|(row-1);
            out->push_back(node);
        }
        toRow = row-1;
        toCol = col+1;
        if (east && !northDoor && !eastDoor && ((Grid*)field_0xC)->CanStep(row, col, toRow, toCol) && (!field_0x4 || !((Grid*)field_0xC)->CellRingCounter(toRow, toCol))) {
            node = ((col+1)<<16)|(row-1);
            out->push_back(node);
        }
    }
    if (south) {
        toRow = row+1;
        toCol = col-1;
        if (west && !southDoor && !westDoor && ((Grid*)field_0xC)->CanStep(row, col, toRow, toCol) && (!field_0x4 || !((Grid*)field_0xC)->CellRingCounter(toRow, toCol))) {
            node = ((col-1)<<16)|(row+1);
            out->push_back(node);
        }
        toRow = row+1;
        toCol = col+1;
        if (east && !southDoor && !eastDoor && ((Grid*)field_0xC)->CanStep(row, col, toRow, toCol) && (!field_0x4 || !((Grid*)field_0xC)->CellRingCounter(toRow, toCol))) {
            node = ((col+1)<<16)|(row+1);
            out->push_back(node);
        }
    }
}

