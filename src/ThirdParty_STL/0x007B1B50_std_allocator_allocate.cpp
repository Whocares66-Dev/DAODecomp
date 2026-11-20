#include <memory>
struct Rec54 { int data[21]; };
// FUNCTION: 0x007B1B50 std::_Allocate<Rec54*>
void* anchor = (void*)(Rec54*(*)(unsigned int, Rec54*))&std::_Allocate<Rec54>;
