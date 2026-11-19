// Candidate for 0x004D9480 Gff4::TypeWord::IsGenericReference.

namespace Gff4 {
struct TypeWord {
    unsigned int value;
    TypeWord(int x) : value(x) {}
    TypeWord(const TypeWord& o) : value(o.value) {}
    int IsGenericReference() const;
};
}

// FUNCTION: 0x004D9480
int Gff4::TypeWord::IsGenericReference() const {
    bool flag = ((value >> 0x1d) & 1) != 0;
    unsigned int lo = value & 0xffff;
    if (flag) {
        if (lo == 0xffff) {
            return 1;
        }
    }
    return 0;
}
