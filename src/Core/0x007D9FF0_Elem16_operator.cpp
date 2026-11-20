#include <list>
struct Elem16 {
    std::list<int> list0;
    int d;
    Elem16& operator=(const Elem16& other);
};
// FUNCTION: 0x007D9FF0
Elem16& Elem16::operator=(const Elem16& other) {
    list0 = other.list0;
    d = other.d;
    return *this;
}
