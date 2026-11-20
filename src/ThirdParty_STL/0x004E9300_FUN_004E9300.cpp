#include <vector>
struct Elem8 { int a, b; };
template<> std::vector<Elem8>::vector(unsigned int);
struct Elem20 { int unk0; std::vector<Elem8> unk4; Elem20() : unk4(0) {} };
// The executable does not identify this vector-derived class; this is an address placeholder.
struct FUN_004E9300_class : std::vector<Elem20> {
    FUN_004E9300_class(unsigned n);
};
// Initializes an empty vector and grows it to the requested number of elements.
// FUNCTION: 0x004E9300
FUN_004E9300_class::FUN_004E9300_class(unsigned n) { if (n > 0) resize(n); }


