#include <vector>
struct Elem8 { int a, b; };
struct Elem14 { unsigned short first, pad; std::vector<Elem8> values; };
namespace std {
template<> void fill<Elem14*, Elem14>(Elem14* first, Elem14* last, const Elem14& value) {
    while (first != last) {
        first->first = value.first;
        first->values = value.values;
        ++first;
    }
}
}
// FUNCTION: 0x004E8200 std::fill<Elem14*>
