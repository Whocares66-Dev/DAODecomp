#include <vector>
#include <algorithm>
#include <utility>
struct Elem14 { int d[5]; Elem14& operator=(const Elem14&); bool operator==(const Elem14&) const; bool operator<(const Elem14&) const; };
// FUNCTION: 0x004E8930 stdext::_Unchecked_move_backward<Elem14*,Elem14*>
Elem14* (*g_0_0)(Elem14*, Elem14*, Elem14*) = &stdext::_Unchecked_move_backward<Elem14*, Elem14*>;
