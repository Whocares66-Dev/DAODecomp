#include <vector>
struct Elem { unsigned short value; Elem& operator=(const Elem& x) { value = x.value; return *this; } };
// FUNCTION: 0x0087EA50 std::vector<Elem>::push_back
template class std::vector<Elem>;
