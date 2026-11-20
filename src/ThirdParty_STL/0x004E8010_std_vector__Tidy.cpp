#include <vector>
namespace std { template<> void vector<void*>::_Tidy(); }
struct Elem14 { int unk0; std::vector<void*> values; };
// FUNCTION: 0x004E8010 std::vector<Elem14>::_Tidy
template class std::vector<Elem14>;
