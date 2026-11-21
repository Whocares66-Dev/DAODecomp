#include <vector>
#include <string>
#include <algorithm>
#include <utility>
namespace OnlineFeatures { struct Achievement { int d[73]; Achievement& operator=(const Achievement&); ~Achievement(); bool operator==(const Achievement&) const; bool operator<(const Achievement&) const; }; }
OnlineFeatures::Achievement* Force(OnlineFeatures::Achievement* a, OnlineFeatures::Achievement* b, OnlineFeatures::Achievement* c) { return stdext::_Unchecked_move_backward(a,b,c); }
// FUNCTION: 0x0047CBE0 stdext::_Unchecked_move_backward<OnlineFeatures::Achievement*,OnlineFeatures::Achievement*>
