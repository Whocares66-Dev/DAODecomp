#include <vector>
struct Elem64 {
    virtual ~Elem64() {}
    int data[15];
};
// FUNCTION: 0x005B7A70 std::vector<Elem64>::_Tidy
template class std::vector<Elem64>;
