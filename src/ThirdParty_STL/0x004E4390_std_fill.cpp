#include <algorithm>
class Resources {
public:
    int unk0;
    Resources& operator=(const Resources& other);
};
struct Elem12 {
    int unk0;
    Resources resources;
    unsigned char unk8;
    char pad[3];
    Elem12& operator=(const Elem12& other) {
        unk0 = other.unk0;
        resources = other.resources;
        unk8 = other.unk8;
        return *this;
    }
};
namespace std {
template<> void fill<Elem12*, Elem12>(Elem12* first, Elem12* last, const Elem12& value) {
    while (first != last) { *first = value; ++first; }
}
}
// FUNCTION: 0x004E4390 std::fill<Elem12*,Elem12>



