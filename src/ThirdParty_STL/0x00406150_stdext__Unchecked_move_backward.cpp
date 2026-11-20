#include <vector>
#include <string>
#include <algorithm>
#include <utility>
struct W { int p[7]; W& operator=(const W&); ~W(); bool operator==(const W&) const; bool operator<(const W&) const; };
W* Force(W* a, W* b, W* c) { return stdext::_Unchecked_move_backward(a,b,c); }
// FUNCTION: 0x00406150 stdext::_Unchecked_move_backward<W*,W*>
