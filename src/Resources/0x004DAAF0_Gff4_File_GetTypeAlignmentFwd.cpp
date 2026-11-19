namespace Gff4 {
struct TypeWord {
    unsigned int value;
    TypeWord() {}
    TypeWord(const TypeWord& o) : value(o.value) {}
};

class File {
public:
    unsigned int GetTypeAlignment(TypeWord typeWord);
    unsigned int GetTypeAlignmentFwd(TypeWord typeWord);
};
}

// FUNCTION: 0x004DAAF0
unsigned int Gff4::File::GetTypeAlignmentFwd(TypeWord typeWord) {
    return GetTypeAlignment(typeWord);
}
