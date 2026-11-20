#include <windows.h>

void __cdecl _invalid_parameter_noinfo();

namespace Pathfinding {

struct Binding {
    unsigned int a;
    int b;
    unsigned char c;
    unsigned char pad[3];
};

struct BindingVec {
    Binding* first;
    Binding* last;
    Binding* end;

    unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    bool empty() const {
        return size() == 0;
    }
    Binding& operator[](unsigned int i) {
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
    int pad1[7];
    BindingVec savedPlaces;
    unsigned int BlockOffset(unsigned int index);
    void RestoreEntrancePlaces();
};
}

// FUNCTION: 0x00A4A260
void Pathfinding::MapAbstraction::RestoreEntrancePlaces()
{
    while (!savedPlaces.empty()) {
        unsigned int idx = savedPlaces.size() - 1;
        memory[BlockOffset(savedPlaces[idx].a) + savedPlaces[idx].b * 2] = savedPlaces[idx].c;
        savedPlaces.pop_back();
    }
}
