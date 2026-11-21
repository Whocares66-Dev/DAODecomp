#include <vector>
namespace Physics { struct Contact { int a, b; float c, d, e, f, g, h; Contact() {} Contact(const Contact& x) : a(x.a), b(x.b), c(x.c), d(x.d), e(x.e), f(x.f), g(x.g), h(x.h) {} }; }
// FUNCTION: 0x0046D6F0 std::vector<Physics::Contact>::_Insert_n
template class std::vector<Physics::Contact>;
