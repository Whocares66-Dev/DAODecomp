#include <vector>

struct Elem48 {
    int data[10];
    int kind;
    int tail;
    Elem48() : kind(4) {}
};

// FUNCTION: 0x0054C920 std::vector<Elem48>::resize
template class std::vector<Elem48>;
