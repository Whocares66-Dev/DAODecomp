#include <vector>
struct Elem12 { float x,y,z; ~Elem12(); bool operator==(const Elem12& o) const { return x == o.x; } bool operator<(const Elem12& o) const { return x < o.x; } };

// FUNCTION: 0x00824530 std::vector<Elem12>::erase
template std::vector<Elem12>::iterator std::vector<Elem12>::erase(std::vector<Elem12>::iterator, std::vector<Elem12>::iterator);
