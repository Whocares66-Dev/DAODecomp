#include <algorithm>
struct Obj;
typedef bool (*ObjPred)(Obj*, Obj*);
// FUNCTION: 0x007C5030 std::_Unguarded_partition
template std::pair<Obj**, Obj**> std::_Unguarded_partition<Obj**, ObjPred>(Obj**, Obj**, ObjPred);
