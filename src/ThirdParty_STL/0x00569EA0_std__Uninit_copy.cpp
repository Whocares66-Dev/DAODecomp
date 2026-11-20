#include <vector>
struct Elem { __int64 value; bool operator==(const Elem& o) const { return value == o.value; } bool operator<(const Elem& o) const { return value < o.value; } };
// FUNCTION: 0x00569EA0 std::vector<Elem>::_Ucopy
template class std::vector<Elem>;
