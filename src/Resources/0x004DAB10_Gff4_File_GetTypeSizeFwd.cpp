// Candidate for 0x004DAB10 Gff4::File::GetTypeSizeFwd.

namespace Gff4 {
struct TypeWord {
    unsigned int v;
    TypeWord(unsigned int x) : v(x) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};
class File {
public:
    unsigned int GetTypeSize(TypeWord typeWord);
    unsigned int GetTypeSizeFwd(unsigned int typeWord);
};
}

// FUNCTION: 0x004DAB10
unsigned int Gff4::File::GetTypeSizeFwd(unsigned int typeWord) {
    return GetTypeSize(TypeWord(typeWord));
}
