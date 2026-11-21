#include <vector>
namespace std { template<> void vector<void*>::_Tidy() throw(); }
struct Elem20 { int x; std::vector<void*> v; ~Elem20() {} };
// FUNCTION: 0x004E8EE0 std::vector<Elem20>::resize
template class std::vector<Elem20>;
