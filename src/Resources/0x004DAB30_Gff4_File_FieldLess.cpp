namespace Gff4 {
struct TypeWord {
    unsigned int value;
    TypeWord() {}
    TypeWord(const TypeWord& o) : value(o.value) {}
};

class File {
public:
    unsigned int GetTypeAlignment(TypeWord typeWord);
    bool FieldLess(void* a, void* b);
};
}

// FUNCTION: 0x004DAB30
bool Gff4::File::FieldLess(void* a, void* b)
{
    unsigned int alignA = GetTypeAlignment(*(TypeWord*)&((unsigned int*)a)[1]);
    unsigned int alignB = GetTypeAlignment(*(TypeWord*)&((unsigned int*)b)[1]);
    if (alignB < alignA) {
        return true;
    }
    if (alignA < alignB) {
        return false;
    }
    bool less = *(unsigned int*)a < *(unsigned int*)b;
    return less;
}
