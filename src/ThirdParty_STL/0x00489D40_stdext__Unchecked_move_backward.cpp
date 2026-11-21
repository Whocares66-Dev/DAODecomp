#include <vector>
#include <string>
#include <algorithm>
#include <utility>
namespace Online { struct DatedRecord { int d[37]; DatedRecord& operator=(const DatedRecord&); ~DatedRecord(); bool operator==(const DatedRecord&) const; bool operator<(const DatedRecord&) const; }; }
// FUNCTION: 0x00489D40 stdext::_Unchecked_move_backward<Online::DatedRecord*,Online::DatedRecord*>
Online::DatedRecord* Force(Online::DatedRecord* a, Online::DatedRecord* b, Online::DatedRecord* c) { return stdext::_Unchecked_move_backward(a,b,c); }
