#include <memory>
struct Elem20 { int d[5]; };
// FUNCTION: 0x00542B90 std::_Allocate<Elem20*>
void* g = (void*)(Elem20*(*)(unsigned int, Elem20*))&std::_Allocate<Elem20>;
