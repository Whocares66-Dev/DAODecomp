#include <windows.h>

void __cdecl _invalid_parameter_noinfo();

namespace Pathfinding {

struct SuperPlace {
    unsigned int block;
    int entrance;
    unsigned char place;
    unsigned char pad[3];
};

struct SuperPlaceVec {
    SuperPlace* first;
    SuperPlace* last;
    SuperPlace* end;

    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    bool empty() const {
        return size() == 0;
    }
    SuperPlace& operator[](unsigned int i) {
        if (first == 0 || !(i < size())) {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
    void pop_back() {
        if (first != 0 && size() != 0) {
            last = last - 1;
        }
    }
};

struct ByteVec {
    unsigned char* first;
    unsigned char* last;
    unsigned char* end;

    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    unsigned char& operator[](unsigned int i) {
        if (first == 0 || !(i < size())) {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
};

class MapAbstraction {
public:
    int pad0[9];
    ByteVec memory;
    int pad1[11];
    SuperPlaceVec savedSuperPlaces;
    unsigned int BlockOffset(unsigned int index);
    void RestoreSuperEntrancePlaces();
};
}

// FUNCTION: 0x00A4A3B0
void Pathfinding::MapAbstraction::RestoreSuperEntrancePlaces()
{
    while (!savedSuperPlaces.empty()) {
        unsigned int idx = savedSuperPlaces.size() - 1;
        memory[BlockOffset(savedSuperPlaces[idx].block) + savedSuperPlaces[idx].entrance * 2] = savedSuperPlaces[idx].place;
        savedSuperPlaces.pop_back();
    }
}
