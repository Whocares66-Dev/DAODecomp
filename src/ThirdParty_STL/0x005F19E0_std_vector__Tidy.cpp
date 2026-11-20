#include <vector>
#include <string>

struct Elem44 { std::wstring text; int pad[4]; ~Elem44(); };
Elem44::~Elem44() {}
// FUNCTION: 0x005F19E0 std::vector<Elem44>::_Tidy
template class std::vector<Elem44>;
