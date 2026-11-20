#include <vector>
struct Elem12A { int d[3]; Elem12A() { *(unsigned char*)&d[0] = 0; d[1] = 0; d[2] = 0; } };
// FUNCTION: 0x00571DF0 std::vector<Elem12A>::resize
template class std::vector<Elem12A>;
