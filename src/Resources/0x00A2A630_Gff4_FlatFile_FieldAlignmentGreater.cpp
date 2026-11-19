namespace Gff4 {
struct TypeWord {
    unsigned int value;
    TypeWord() {}
    TypeWord(const TypeWord& o) : value(o.value) {}
};

struct FieldDesc {
    int unk0;
    TypeWord type;
};

class File {
public:
    unsigned int GetTypeAlignment(TypeWord t);
};

class FlatFile {
public:
    bool FieldAlignmentGreater(const FieldDesc* a, const FieldDesc* b);
};
}

// FUNCTION: 0x00A2A630
bool Gff4::FlatFile::FieldAlignmentGreater(const FieldDesc* a, const FieldDesc* b)
{
    unsigned int alignA = ((Gff4::File*)this)->GetTypeAlignment(a->type);
    unsigned int alignB = ((Gff4::File*)this)->GetTypeAlignment(b->type);
    return alignB < alignA;
}
